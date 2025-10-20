// Test driver for bit manipulation functions

#include "bitboard.h"

int main(void) {
    unsigned int x = 0;

    x = SetBit(x, 3);
    x = SetBit(x, 7);
    printf("After setting bits 3 and 7:\n");
    PrintBinary(x);
    PrintHex(x);
    printf("bit 7: %u, bit 2: %u\n\n", GetBit(x, 7), GetBit(x, 2));

    x = ToggleBit(x, 3);
    x = ClearBit(x, 7);
    printf("After toggle(3) and clear(7):\n");
    PrintBinary(x);
    PrintHex(x);
    printf("CountBits: %d\n\n", CountBits(x));

    for (int p = 0; p < 32; p += 2)
        x = SetBit(x, p);

    printf("Even bits set:\n");
    PrintBinary(x);
    printf("CountBits: %d\n", CountBits(x));
    printf("Shift left 1:\n");
    PrintBinary(ShiftLeft(x, 1));
    printf("Shift right 3:\n");
    PrintBinary(ShiftRight(x, 3));

    printf("\nShift edge cases:\n");
    PrintBinary(ShiftLeft(1u, 40));
    PrintBinary(ShiftRight(0x80000000u, 40));

    return 0;
}