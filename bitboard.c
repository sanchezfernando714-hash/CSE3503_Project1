// Bit manipulation implementation

#include "bitboard.h"

static int clamp_shift(int k) {
    if (k < 0) return 0;
    if (k > 31) return 31;
    return k;
}

static bool valid_pos(int p) {
    return p >= 0 && p < 32;
}

unsigned int SetBit(unsigned int value, int position) {
    if (!valid_pos(position)) return value;
    return value | (1u << position);
}

unsigned int ClearBit(unsigned int value, int position) {
    if (!valid_pos(position)) return value;
    return value & ~(1u << position);
}

unsigned int ToggleBit(unsigned int value, int position) {
    if (!valid_pos(position)) return value;
    return value ^ (1u << position);
}

unsigned int GetBit(unsigned int value, int position) {
    if (!valid_pos(position)) return 0u;
    return (value >> position) & 1u;
}

int CountBits(unsigned int value) {
    int count = 0;
    while (value) {
        value &= (value - 1);
        ++count;
    }
    return count;
}

unsigned int ShiftLeft(unsigned int value, int positions) {
    int k = clamp_shift(positions);
    return value << k;
}

unsigned int ShiftRight(unsigned int value, int positions) {
    int k = clamp_shift(positions);
    return value >> k;
}

void PrintBinary(unsigned int value) {
    for (int i = 31; i >= 0; --i) {
        putchar(((value >> i) & 1u) ? '1' : '0');
        if (i % 4 == 0 && i != 0) putchar(' ');
    }
    putchar('\n');
}

void PrintHex(unsigned int value) {
    printf("0x%08X\n", value);
}
