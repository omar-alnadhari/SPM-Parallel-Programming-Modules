#include <iostream>     // For console output: cout and cerr
#include <vector>       // For dynamic arrays
#include <cstdint>      // For fixed-width integer types like uint64_t
#include <random>       // For deterministic key generation from a seed
#include <chrono>       // For timing
#include <stdexcept>    // For runtime errors
#include <string>       // For converting argv strings to numbers

// Check whether P is a power of two.
// This is important because later we use: (P - 1) as a bitmask.
// That trick is correct only when P = 2, 4, 8, 16, ...
bool is_power_of_two(std::uint64_t x)
{
	return x != 0 && (x & (x - 1)) == 0;
}

// A simple 64-bit mixing function.
// The idea is to "shuffle" the bits of the key so that partition IDs
// are distributed more reasonably across partitions
static inline std::uint64_t mix64(std::uint64_t x)
{
    x += 0x9E3779B97F4A7C15ULL;
    x ^= (x >> 33);
    x ^= (x << 21);
    x ^= (x >> 11);
    return x;
}

// Map a 64-bit key to a partition ID in the range [0, P).
// Since P is assumed to be a power of two, we can use:
// mixed & (P - 1)
// instead of modulo, which is often faster.
static inline std::uint64_t map_to_partition(std::uint64_t key, std::uint64_t P)
{
	std::uint64_t mixed = mix64(key);
	return mixed & (P - 1);
}

// This is the main plain C++ kernel.
// It processes all keys and computes the partition ID for each one.
void compute_partitions_plain(const std::vector<std::uint64_t>& keys,
	std::vector<std::uint64_t>& part_id,
	std::uint64_t P)
{
	// Ensure that the output array has the same size as the input array.
	if (part_id.size() != keys.size())
	{
		throw std::runtime_error("part_id size must match keys size");
	}

	// Main loop: for each key, compute its partition ID.
	for (std::size_t i = 0; i < keys.size(); ++i)
	{
		part_id[i] = map_to_partition(keys[i], P);
	}
}

// Compute a checksum over the output array.
// This gives us a compact way to compare results without printing
// the full output array.
std::uint64_t compute_checksum(const std::vector<std::uint64_t>& part_id)
{
	std::uint64_t checksum = 1469598103934665603ULL; // Fixed initial value

	for (std::size_t i = 0; i < part_id.size(); ++i)
	{
		checksum ^= part_id[i];
		checksum *= 1099511628211ULL; // Simple mixing step
	}

	return checksum;
}

int main(int argc, char* argv[])
{
	// The program expects exactly 3 command-line arguments:
	// N P seed
	// Example:
	// ./plain 1000000 256 42
	if (argc != 4)
	{
		std::cerr << "Usage: " << argv[0] << " <N> <P> <seed>\n";
		return 1;
	}

	// Convert command-line arguments from strings to numbers.
	std::size_t N = static_cast<std::size_t>(std::stoull(argv[1]));
	std::uint64_t P = std::stoull(argv[2]);
	std::uint64_t seed = std::stoull(argv[3]);

	// Require P to be a power of two.
	if (!is_power_of_two(P))
	{
		std::cerr << "Error: P must be a power of two (2, 4, 8, 16, ...)\n";
		return 1;
	}

	// Allocate the input keys array.
	std::vector<std::uint64_t> keys(N);

	// Allocate the output partition ID array.
	std::vector<std::uint64_t> part_id(N);

	// Deterministic pseudo-random number generator.
	// Same seed => same sequence of keys.
	std::mt19937_64 rng(seed);

	// Fill the keys array.
	for (std::size_t i = 0; i < N; ++i)
	{
		keys[i] = rng();
	}

	// Start timing the kernel.
	auto start = std::chrono::high_resolution_clock::now();

	// Run the plain C++ partition mapping kernel.
	compute_partitions_plain(keys, part_id, P);

	// Stop timing.
	auto end = std::chrono::high_resolution_clock::now();

	// Compute elapsed time in seconds.
	std::chrono::duration<double> elapsed = end - start;
	double time_seconds = elapsed.count();

	// Compute a checksum for result verification.
	std::uint64_t checksum = compute_checksum(part_id);

	// Compute throughput = number of processed elements per second.
	double throughput = 0.0;
	if (time_seconds > 0.0)
	{
		throughput = static_cast<double>(N) / time_seconds;
	}

	// Print a short summary.
	std::cout << "N          = " << N << "\n";
	std::cout << "P          = " << P << "\n";
	std::cout << "seed       = " << seed << "\n";
	std::cout << "time_sec   = " << time_seconds << "\n";
	std::cout << "throughput = " << throughput << " elements/s\n";
	std::cout << "checksum   = " << checksum << "\n";

	return 0;
}
