/* htable.c */

#include "htable.h"

Hash hash_naive(uint8_t *input, uint16_t size)
{
    // "abcd" --> 21 bit number
    // char -> Ascii
    
    // 'a', 'b', 'c', 'd'
    // string -> [Char]

    // [Char] -> [Int]
    // Ascii Hex numbers
    // 61 62 63 64

    // [Int] -> Int
    // 61 + 62 + 63 + 64 = 250 
    // sum = 0x0184

    Hash hash;
    uint16_t x;
    uint8_t *p;

    hash.hash = 0;
    for (p=input, x=0; x<size; p++,x++)
        hash.hash += *p;

    return hash;
}

int main(int argc, char *argv[])
{
    uint8_t *str;
    uint16_t size;

    Hash h;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s STRING\n", *argv);
        return -1;
    }

    str = (uint8_t *)argv[1];
    size = (uint16_t)strlen((char *)str);
    
    h = hash(str, size);
    printf("0x%.05x\n", (unsigned int)h.hash);
    
    return 0;
}