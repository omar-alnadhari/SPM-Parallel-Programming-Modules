#include <iostream>     // For console output
#include <vector>       // For dynamic arrays
#include <cstdint>      // For uint64_t
#include <random>       // For deterministic key generation
#include <chrono>       // For timing
#include <stdexcept>    // For runtime errors
#include <string>       // For argv parsing
#include <immintrin.h>  // For AVX2 intrinsics

// Check whether P is a power of two.
bool is_power_of_two(std::uint64_t x)
{
    return x != 0 && (x & (x - 1)) == 0;
}

// Broadcast a 64-bit value to all 4 lanes of an AVX2 register.
static inline __m256i set1_u64(std::uint64_t x)
{
    return _mm256_set1_epi64x(static_cast<long long>(x));
}

// Scalar 64-bit mixing function.
// This is kept exactly the same as in the plain version.
static inline std::uint64_t mix64_scalar(std::uint64_t x)
{
    x += 0x9E3779B97F4A7C15ULL;
    x ^= (x >> 33);
    x ^= (x << 21);
    x ^= (x >> 11);
    return x;
}

// Scalar key -> partition mapping.
// This is used for the tail loop.
static inline std::uint64_t map_to_partition_scalar(std::uint64_t key, std::uint64_t P)
{
    std::uint64_t mixed = mix64_scalar(key);
    return mixed & (P - 1);
}

// Emulate packed 64-bit multiplication modulo 2^64 using AVX2.
// AVX2 does not provide a direct packed 64-bit low multiplication,
// so we build it from 32-bit partial products.
//
// For each 64-bit lane:
// a = a_hi * 2^32 + a_lo
// b = b_hi * 2^32 + b_lo
//
// low64(a * b) = a_lo*b_lo + ((a_hi*b_lo + a_lo*b_hi) << 32) mod 2^64
static inline __m256i mullo_u64_avx2(__m256i a, __m256i b)
{
    __m256i a_hi = _mm256_srli_epi64(a, 32);
    __m256i b_hi = _mm256_srli_epi64(b, 32);

    __m256i lo_lo = _mm256_mul_epu32(a, b);
    __m256i hi_lo = _mm256_mul_epu32(a_hi, b);
    __m256i lo_hi = _mm256_mul_epu32(a, b_hi);

    __m256i cross = _mm256_add_epi64(hi_lo, lo_hi);
    __m256i cross_shifted = _mm256_slli_epi64(cross, 32);

    return _mm256_add_epi64(lo_lo, cross_shifted);
}

// AVX2 version of the same 64-bit mixing function.
// It applies the same operations as the scalar version,
// but on 4 keys at a time.
static inline __m256i mix64_avx2(__m256i x)
{
    const __m256i c1 = set1_u64(0x9E3779B97F4A7C15ULL);

    x = _mm256_add_epi64(x, c1);

    __m256i t1 = _mm256_srli_epi64(x, 33);
    x = _mm256_xor_si256(x, t1);

    __m256i t2 = _mm256_slli_epi64(x, 21);
    x = _mm256_xor_si256(x, t2);

    __m256i t3 = _mm256_srli_epi64(x, 11);
    x = _mm256_xor_si256(x, t3);

    return x;
}

// AVX2 version of key -> partition mapping.
static inline __m256i map_to_partition_avx2(__m256i keys_vec, std::uint64_t P)
{
    __m256i mixed = mix64_avx2(keys_vec);
    __m256i mask = set1_u64(P - 1);
    return _mm256_and_si256(mixed, mask);
}

// Main AVX2 kernel.
// It processes 4 uint64_t keys per iteration using AVX2,
// then handles any remaining elements with a scalar tail loop.
void compute_partitions_avx2(const std::vector<std::uint64_t>& keys,
                             std::vector<std::uint64_t>& part_id,
                             std::uint64_t P)
{
    if (part_id.size() != keys.size())
    {
        throw std::runtime_error("part_id size must match keys size");
    }

    std::size_t i = 0;
    std::size_t N = keys.size();
    std::size_t simd_end = (N / 4) * 4;

    for (; i < simd_end; i += 4)
    {
        __m256i keys_vec = _mm256_loadu_si256(
            reinterpret_cast<const __m256i*>(&keys[i])
        );

        __m256i part_vec = map_to_partition_avx2(keys_vec, P);

        _mm256_storeu_si256(
            reinterpret_cast<__m256i*>(&part_id[i]),
            part_vec
        );
    }

    // Scalar tail for leftover elements.
    for (; i < N; ++i)
    {
        part_id[i] = map_to_partition_scalar(keys[i], P);
    }
}

// Compute a checksum over the output array.
std::uint64_t compute_checksum(const std::vector<std::uint64_t>& part_id)
{
    std::uint64_t checksum = 1469598103934665603ULL;

    for (std::size_t i = 0; i < part_id.size(); ++i)
    {
        checksum ^= part_id[i];
        checksum *= 1099511628211ULL;
    }

    return checksum;
}

int main(int argc, char* argv[])
{
    // Expected arguments:
    // ./avx2 <N> <P> <seed>
    if (argc != 4)
    {
        std::cerr << "Usage: " << argv[0] << " <N> <P> <seed>\n";
        return 1;
    }

    std::size_t N = static_cast<std::size_t>(std::stoull(argv[1]));
    std::uint64_t P = std::stoull(argv[2]);
    std::uint64_t seed = std::stoull(argv[3]);

    if (!is_power_of_two(P))
    {
        std::cerr << "Error: P must be a power of two (2, 4, 8, 16, ...)\n";
        return 1;
    }

    std::vector<std::uint64_t> keys(N);
    std::vector<std::uint64_t> part_id(N);

    std::mt19937_64 rng(seed);

    for (std::size_t i = 0; i < N; ++i)
    {
        keys[i] = rng();
    }

    auto start = std::chrono::high_resolution_clock::now();

    compute_partitions_avx2(keys, part_id, P);

    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end - start;
    double time_seconds = elapsed.count();

    std::uint64_t checksum = compute_checksum(part_id);

    double throughput = 0.0;
    if (time_seconds > 0.0)
    {
        throughput = static_cast<double>(N) / time_seconds;
    }

    std::cout << "N          = " << N << "\n";
    std::cout << "P          = " << P << "\n";
    std::cout << "seed       = " << seed << "\n";
    std::cout << "time_sec   = " << time_seconds << "\n";
    std::cout << "throughput = " << throughput << " elements/s\n";
    std::cout << "checksum   = " << checksum << "\n";

    return 0;
}
