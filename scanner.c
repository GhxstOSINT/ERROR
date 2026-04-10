#include <stdio.h>
#include <stdlib.h>

// THE TARGET: The player must change this from 0 to 1 using %n
int access_level = 0; 

void setup() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

int main() {
    setup();
    char buffer[128];

    printf("=== DMLE Legacy Badge Scanner ===\n");
    // Dawlish leaves a debug print leaking the exact memory address
    printf("[DEBUG] access_level variable mapped at: %p\n", &access_level);
    
    printf("Enter Badge ID to scan: ");
    fgets(buffer, sizeof(buffer), stdin);

    // THE VULNERABILITY: 
    // printf(buffer) allows format string injection (%x, %n)
    printf("Scanned ID: ");
    printf(buffer);

    // The Check
    if (access_level != 0) {
        printf("\n[+] Manual Override Detected! Access Granted.\n");
        printf("CTF{d4wl1sh_f0rg0t_t0_us3_p3rc3nt_s}\n");
    } else {
        printf("\n[-] Access Denied. (access_level is %d)\n", access_level);
    }

    return 0;
}
