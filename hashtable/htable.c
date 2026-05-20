/* htable.c */

#include "htable.h"

void zero(uint8_t* buf, uint16_t size) {
    uint8_t* p;
    uint16_t n;

    for(p=buf, n=0; n<size; p++, n++)
        *p=0;
}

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

uint16_t Example_genhashes(uint8_t *infile, uint8_t *outfile) 
{
    uint16_t n, size;
    FILE *in;
    int out;
    Hash h;
    uint8_t buf[128];

    in = fopen((char *)infile, "r");
    out = open((char *)outfile, 
                O_WRONLY|O_CREAT, 00644);
    assert(in && out);

    zero(buf, 128);
    while (fgets((char *)buf, 127, in)) {
        size = (uint16_t) strlen((char *)buf);

        if (size < 1) {
            zero(buf, 128);
            continue;
        }

        *(buf+ --size)=0;
        h = hash(buf, size);

        dprintf(out, "0x%.05x %s\n", (unsigned int)h.hash, buf);
        n++;
        zero(buf, 128);
    }

    close(out);
    fclose(in);

    return n;
}

int main(int argc, char *argv[])
{
    uint8_t *infile, *outfile;
    uint16_t x;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s INFILE OUTFILE\n", *argv);
        return -1;
    }

    infile = (uint8_t *)argv[1];
    outfile = (uint8_t *)argv[2];
    printf("\nGenerating hashes...");
    fflush(stdout);

    x = Example_genhashes(infile, outfile);
    printf("%d\n", x);

    return 0;
}

// int main(int argc, char *argv[])
// {
//     uint8_t *str;
//     uint16_t size;

//     Hash h;

//     if (argc < 2) {
//         fprintf(stderr, "Usage: %s STRING\n", *argv);
//         return -1;
//     }

//     str = (uint8_t *)argv[1];
//     size = (uint16_t)strlen((char *)str);
    
//     h = hash(str, size);
//     printf("0x%.05x\n", (unsigned int)h.hash);
    
//     return 0;
// }