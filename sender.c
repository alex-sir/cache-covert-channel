/**
 * Student Name : [Insert Full Name]
 * Course       : CPT_S 426: Hardware, Hardware Security, and Hardware Reverse
 *                           Engineering
 * Term         : Spring 2026
 * Instructor   : Asma Jodeiri Akbarfam
 * TA           : Alex Carbajal
 * Assignment   : Project #8 - Cache Covert Channel
 * File         : sender.c
 **/

#include <fcntl.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>
#include <x86intrin.h>

// ---------------------------------------------------------
// Configuration Parameters
// This value MUST exactly match the receiver's configuration.
// ---------------------------------------------------------
#define CYCLES_PER_BIT 5000000

// Helper function to print strings strictly using POSIX system calls.
// Avoids the cache pollution caused by standard C libraries.
void print_str(const char *str) {
  int len = 0;
  while (str[len])
    len++;
  write(STDOUT_FILENO, str, len);
}

// =========================================================
// PHASE 2: The Eviction Primitive
// =========================================================
void flush_target(volatile void *target, uint64_t duration_cycles) {
  uint64_t start;

  // TODO: Record the starting timestamp.

  // TODO: Create a loop that continues until (current_time - start_time)
  // exceeds the duration_cycles.
  // Inside the loop:
  // 1. Use the appropriate x86 intrinsic to flush the target address from the
  // cache.
  // 2. Implement a small busy-wait delay (e.g., loop 100 times doing nothing)
  //    to avoid saturating the CPU's memory controller.
}

// Helper to idle for a specific number of cycles (sending a '0' bit)
void wait_cycles(uint64_t duration_cycles) {
  uint64_t start;

  // TODO: Record the starting timestamp.

  // TODO: Create a busy-wait loop that simply spins until the duration is met.
}

// =========================================================
// PHASE 3: Encoding
// =========================================================
void send_bit(int bit, volatile void *target) {
  // TODO: If the bit is 1, flush for CYCLES_PER_BIT.

  // TODO: If the bit is 0, wait for CYCLES_PER_BIT.
}

// =========================================================
// PHASE 4: Framing and Transmission
// =========================================================
void send_char(char c, volatile void *target) {
  // 1. Sync: Send a Start Bit.
  // TODO: Transmit a '1' to wake up the receiver.

  // 2. Payload: Send the 8 data bits.
  for (int i = 0; i < 8; i++) {
    // TODO: Extract the i-th bit of the character 'c' using bitwise operations.
    // Transmit the extracted bit.
  }

  // 3. Buffer: Send a Stop Bit.
  // TODO: Transmit a '0' to signal the end of the byte.
}

int main() {
  // =========================================================
  // PHASE 1: Establishing the Shared Target
  // =========================================================
  // Open a common read-only system binary to target the OS page cache.
  int fd = open("/bin/ls", O_RDONLY);
  if (fd < 0) {
    print_str("Error: Cannot open target file.\n");
    return 1;
  }

  // TODO: Map the file into memory using mmap.
  // Constraints: The mapping MUST be MAP_PRIVATE. It must exactly match
  // the receiver's mapping strategy.
  volatile uint8_t *target = NULL; // Replace NULL with the correct mmap call

  if (target == MAP_FAILED) {
    print_str("Error: Memory mapping failed.\n");
    return 1;
  }

  char buf[256];
  while (1) {
    print_str("Type a message: ");

    // Capture input strictly using the 'read' syscall to minimize noise.
    int n = read(STDIN_FILENO, buf, sizeof(buf));
    if (n <= 0)
      break;

    for (int i = 0; i < n; i++) {
      // Ignore the newline character triggered by pressing Enter
      if (buf[i] == '\n')
        continue;

      // Transmit the character
      send_char(buf[i], target);

      // Pause between characters to ensure clean separation and
      // allow the receiver time to print and reset.
      wait_cycles(CYCLES_PER_BIT * 4);
    }
    print_str("\n");
  }
  return 0;
}
