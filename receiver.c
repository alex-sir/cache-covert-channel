/**
 * Student Name : [Insert Full Name]
 * Course       : CPT_S 426: Hardware, Hardware Security, and Hardware Reverse
 *                           Engineering
 * Term         : Spring 2026
 * Instructor   : Asma Jodeiri Akbarfam
 * TA           : Alex Carbajal
 * Assignment   : Project #8 - Cache Covert Channel
 * File         : receiver.c
 **/

#include <fcntl.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>
#include <x86intrin.h>

// ---------------------------------------------------------
// Configuration Parameters
// NOTE: These values require tuning based on the specific
// CPU architecture and system load (e.g., Ubuntu VM overhead).
// ---------------------------------------------------------
#define CYCLES_PER_BIT 5000000 // Determines the transmission window duration
#define THRESHOLD                                                              \
  200 // Latency threshold distinguishing L1/L2 hits from DRAM fetches

// Helper function to print strings strictly using system calls.
// Using standard C libraries (like printf) introduces massive overhead
// and cache pollution, which destroys the side-channel accuracy.
void print_str(const char *str) {
  int len = 0;
  while (str[len])
    len++;
  write(STDOUT_FILENO, str, len);
}

// =========================================================
// PHASE 2: The Measurement Primitive
// =========================================================
int measure_access(volatile void *target) {
  uint64_t start, end;
  unsigned int aux;

  // TODO: Serialize execution to prevent out-of-order execution noise.
  // Hint: Modern CPUs execute instructions out of order. Use the
  // appropriate x86 intrinsic memory fence to ensure all previous
  // instructions complete before starting the timer.

  // TODO: Record the starting timestamp.
  // Hint: Use the appropriate x86 intrinsic for reading the Time Stamp Counter.

  // Perform a volatile read from the target memory address.
  // 'volatile' ensures the compiler does not optimize this memory access away.
  volatile uint8_t tmp = *(volatile uint8_t *)target;

  // TODO: Record the ending timestamp and serialize again to stop the timer
  // accurately.

  // TODO: Return the calculated latency (end - start).
  return 0; // Placeholder
}

int main() {
  // =========================================================
  // PHASE 1: Establishing the Shared Target
  // =========================================================
  // Open a common read-only system binary. This targets the OS page cache.
  int fd = open("/bin/ls", O_RDONLY);
  if (fd < 0) {
    print_str("Error: Cannot open target file.\n");
    return 1;
  }

  // TODO: Map the file into memory using mmap.
  // Constraints: The mapping MUST be private to comply with project rules
  // prohibiting explicit shared address spaces for communication.
  volatile uint8_t *target = NULL; // Replace NULL with the correct mmap call

  if (target == MAP_FAILED) {
    print_str("Error: Memory mapping failed.\n");
    return 1;
  }

  // Force an initial read to ensure the page is loaded into physical memory.
  volatile uint8_t force_load = *target;

  print_str("Please press enter to start:");
  char dummy;
  read(STDIN_FILENO, &dummy, 1);
  print_str("Receiver starts listening.\n");

  while (1) {
    int miss_count = 0;
    int total_probes = 0;
    uint64_t start_time = __rdtsc();

    // =========================================================
    // PHASE 3: Synchronization (Finding the Start Bit)
    // =========================================================
    while (1) {
      // TODO: Continuously probe the target address using measure_access().
      // Compare the returned latency against the THRESHOLD.
      // If latency > THRESHOLD, increment miss_count.
      // Always increment total_probes to track the sample size.

      // Check the channel state periodically (e.g., at fractions of a bit
      // interval).
      if (__rdtsc() - start_time > (CYCLES_PER_BIT / 10)) {

        // TODO: Calculate the ratio of cache misses to total probes.
        // If the ratio exceeds a determined threshold (e.g., > 0.5),
        // a start bit (a continuous stream of flushed lines) has been detected.
        // If detected, break out of this synchronization loop.

        // Reset counters if a start bit was not detected within this window.
        miss_count = 0;
        total_probes = 0;
        start_time = __rdtsc();
      }

      // Short delay to prevent overwhelming the CPU's hardware prefetcher,
      // which could mask intentional evictions.
      for (volatile int i = 0; i < 50; i++)
        ;
    }

    // =========================================================
    // PHASE 4: Demodulation and Decoding
    // =========================================================

    // Phase Alignment: Wait half a bit interval. This shifts the sampling
    // window to the middle of the sender's signal, preventing edge-case errors.
    uint64_t align_start = __rdtsc();
    while (__rdtsc() - align_start < (CYCLES_PER_BIT / 2))
      ;

    char received_char = 0;

    // Process the 8 data bits for a single character byte
    for (int i = 0; i < 8; i++) {
      uint64_t bit_start = __rdtsc();
      miss_count = 0;
      total_probes = 0;

      // Sample continuously for the duration of exactly one bit interval
      while (__rdtsc() - bit_start < CYCLES_PER_BIT) {
        // TODO: Probe the target address.
        // Update miss_count and total_probes based on the latency.

        for (volatile int j = 0; j < 50; j++)
          ;
      }

      // TODO: Decode the binary bit based on the sample ratios.
      // If the percentage of misses is significant, the sender transmitted a
      // '1'. Otherwise, it transmitted a '0'.
      int bit = 0; // Placeholder for the decoded bit (0 or 1)

      // TODO: Apply bitwise operations to construct the final character.
      // Shift the detected bit into the correct position within
      // 'received_char'.
    }

    // Wait for the sender's stop bit period to conclude before printing or
    // resetting.
    uint64_t stop_start = __rdtsc();
    while (__rdtsc() - stop_start < CYCLES_PER_BIT)
      ;

    // Print the successfully decoded character to the terminal.
    write(STDOUT_FILENO, &received_char, 1);
  }
  return 0;
}
