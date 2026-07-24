#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

// In a real scenario, this would contain machine opcodes to perform some action.
// \x90 = NOP (No Operation)
// \xc3 = RET (Return)

// example for x86_64 (64-bit) architecture:
// This payload is a simple example that prints "Hello, World!" to the console.
unsigned char payload[] = "\x48\xc7\xc0\x01\x00\x00\x00\x48\xc7\xc7\x01\x00\x00\x00\x48\x8d\x35\x12\x00\x00\x00\x48\xc7\xc2\x0e\x00\x00\x00\x0f\x05\x48\xc7\xc0\x3c\x00\x00\x00\x48\x31\xff\x0f\x05\x48\x65\x6c\x6c\x6f\x2c\x20\x57\x6f\x72\x6c\x64\x21\x0a";

void debug() {
    printf("[*] Debug: Payload size is %zu bytes\n", sizeof(payload));

    // Allocate executable memory with PROT_EXEC (Execute) permission
    void* ExecutePayload = mmap(NULL, sizeof(payload), PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    // Check if mmap failed
    if (ExecutePayload == MAP_FAILED) {
        perror("[-] mmap failed");
        exit(1);
    }

    printf("[*] Debug: Executable payload allocated at %p\n", ExecutePayload);

    // Copy the raw binary into the allocated executable memory
    memcpy(ExecutePayload, payload, sizeof(payload));

    // Cast the memory pointer to a function pointer and execute it
    void (*func)() = (void (*)())ExecutePayload;

    printf("[*] Debug: Executing payload...\n");

    // Execute the payload
    func();

    printf("[*] Debug: Payload execution completed.\n");

    // Free the allocated executable memory
    munmap(ExecutePayload, sizeof(payload));

    printf("[*] Debug: Executable payload deallocated.\n");
}

int main() {
    printf("[*] Starting executable memory allocation...\n");
    debug();
    return 0;
}