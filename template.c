#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

// Binary instruction for payload
// This is a simple x86 (32-bit) payload that does nothing harmful.
// In a real scenario, this would contain machine opcodes to perform some action.
// \x90 = NOP (No Operation)
// \xc3 = RET (Return)

unsigned char payload[] = "\x90\x90\x90\x90\xc3";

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