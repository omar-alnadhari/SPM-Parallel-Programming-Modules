#include <iostream>
#include <vector>
#include <cstdint>
#include <random>
#include <string>
#include <stdexcept>
#include <immintrin.h>

// Check whether P is a power of two.
bool is_power_of_two(std::uint64_t x)
{
    return x != 0 && (x & (x - 1)) == 0;
}

// Broadcast one 64-bit value to all AVX2 lanes.
static inline __m256i set1_u64(std::uint64_t x)
{
    return _mm256_set1_epi64x(static_cast<long long>(x));
}

// Scalar mixing function (same as current main.cpp)
static inline std::uint64_t mix64_scalar(std::uint64_t x)
{
    x += 0x9E3779B97F4A7C15ULL;
    x ^= (x >> 33);
    x ^= (x << 21);
    x ^= (x >> 11);
    return x;
}

// Scalar key -> partition mapping
static inline std::uint64_t map_to_partition_scalar(std::uint64_t key, std::uint64_t P)
{
    std::uint64_t mixed = mix64_scalar(key);
    return mixed & (P - 1);
}

// AVX2 mixing function (same as current avx2.cpp)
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

// AVX2 key -> partition mapping
static inline __m256i map_to_partition_avx2(__m256i keys_vec, std::uint64_t P)
{
    __m256i mixed = mix64_avx2(keys_vec);
    __m256i mask = set1_u64(P - 1);
    return _mm256_and_si256(mixed, mask);
}

// Scalar implementation
void compute_scalar(const std::vector<std::uint64_t>& keys,
                    std::vector<std::uint64_t>& out,
                    std::uint64_t P)
{
    if (out.size() != keys.size())
    {
        throw std::runtime_error("Output size must match input size");
    }

    for (std::size_t i = 0; i < keys.size(); ++i)
    {
        out[i] = map_to_partition_scalar(keys[i], P);
    }
}

// AVX2 implementation
void compute_avx2(const std::vector<std::uint64_t>& keys,
                  std::vector<std::uint64_t>& out,
                  std::uint64_t P)
{
    if (out.size() != keys.size())
    {
        throw std::runtime_error("Output size must match input size");
    }

    std::size_t i = 0;
    std::size_t N = keys.size();
    std::size_t simd_end = (N / 4) * 4;

    for (; i < simd_end; i += 4)
    {
        __m256i keys_vec = _mm256_loadu_si256(
            reinterpret_cast<const __m256i*>(&keys[i])
        );

        __m256i out_vec = map_to_partition_avx2(keys_vec, P);

        _mm256_storeu_si256(
            reinterpret_cast<__m256i*>(&out[i]),
            out_vec
        );
    }

    // Tail loop
    for (; i < N; ++i)
    {
        out[i] = map_to_partition_scalar(keys[i], P);
    }
}

int main(int argc, char* argv[])
{
    // Example:
    // ./bin/compare_small 17 256 42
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
        std::cerr << "Error: P must be a power of two.\n";
        return 1;
    }

    std::vector<std::uint64_t> keys(N);
    std::vector<std::uint64_t> out_scalar(N);
    std::vector<std::uint64_t> out_avx2(N);

    std::mt19937_64 rng(seed);
    for (std::size_t i = 0; i < N; ++i)
    {
        keys[i] = rng();
    }

    compute_scalar(keys, out_scalar, P);
    compute_avx2(keys, out_avx2, P);

    bool ok = true;

    for (std::size_t i = 0; i < N; ++i)
    {
        if (out_scalar[i] != out_avx2[i])
        {
            ok = false;
            std::cout << "Mismatch at index " << i
                      << ": scalar=" << out_scalar[i]
                      << ", avx2=" << out_avx2[i] << "\n";
            break;
        }
    }

    if (ok)
    {
        std::cout << "Element-by-element comparison: OK\n";
        std::cout << "All " << N << " output elements match.\n";
    }

    return ok ? 0 : 1;
}
