# Compiler to use
CC = gcc

# Compiler flags
# -O2: Optimize for speed, crucial for consistent timing measurements
CFLAGS = -O2

# Default target executed when typing 'make'
all: sender receiver

# Target for compiling the sender executable
sender: sender.c
	$(CC) $(CFLAGS) sender.c -o sender

# Target for compiling the receiver executable
receiver: receiver.c
	$(CC) $(CFLAGS) receiver.c -o receiver

# Target for cleaning up compiled binaries
# Executed by typing 'make clean'
clean:
	rm -f sender receiver
