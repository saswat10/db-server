/* htable.h */

#define _GNU_SOURCE

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <fcntl.h>

#define hash(x,y) hash_naive(x,y)

struct s_hash {
    unsigned int hash:21;
};
typedef struct s_hash Hash;

Hash hash(uint8_t*, uint16_t);
int main(int, char**);
uint16_t Example_genhashes(uint8_t*, uint8_t*);
