#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

//Assembly function (defined in crc.asm)
extern uint8_t crc_asm(uint8_t* data, int len);

//Compute CRC-8 using the assembly function
uint8_t crc_compute(uint8_t* data, int len) {
    if (len <= 0) return 0;
    return crc_asm(data, len);
}

//Compare computed CRC to a given checksum
int crc_check(uint8_t* data, int len, uint8_t received_crc) {
    if (len <= 0) return 0;
    uint8_t computed_crc = crc_compute(data, len);
    return computed_crc == received_crc;
}

//Print a byte array in hex
void print_bytes(uint8_t* data, int len) {
    for (int i = 0; i < len; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

//Randomly flip 1 bit in a copy of the message
void randomly_corrupt(uint8_t* dest, uint8_t* src, int len) {
    for (int i = 0; i < len; i++) {
        dest[i] = src[i]; // copy original
    }
    int byte_index = rand() % len; // random byte
    int bit_index = rand() % 8;    // random bit
    dest[byte_index] ^= (1 << bit_index); // flip that bit
}

int main() {
    srand(time(NULL)); // seed random number generator

    //Original message
    uint8_t message[] = {0x12, 0x34, 0xAB};
    int length = sizeof(message) / sizeof(message[0]);

    //Calculate correct checksum
    uint8_t checksum = crc_compute(message, length);

    //Randomly decide to corrupt or not
    int corrupt = rand() % 2;

    uint8_t test_message[3];
    if (corrupt) {
        randomly_corrupt(test_message, message, length);
        printf("Corrupted Message (random bit flipped): ");
    } else {
        for (int i = 0; i < length; i++) test_message[i] = message[i];
        printf("Original Message (not changed): ");
    }

    print_bytes(test_message, length);
    printf("Given Checksum: 0x%02X\n", checksum);

    // Run CRC checker
    if (crc_check(test_message, length, checksum)) {
        printf("CRC says: VALID\n");
        if (corrupt) {
            printf("ERROR: Corruption was not detected!\n");
        }
    } else {
        printf("CRC says: INVALID\n");
        if (corrupt) {
            printf("GOOD: Corrupted message was caught.\n");
        } else {
            printf("ERROR: Original message was wrongly flagged as invalid.\n");
        }
    }

    return 0;
}
