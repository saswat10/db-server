/* tree.h */

#define _GNU_SOURCE

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <assert.h>
#include <errno.h>

#define TagRoot 1 /* 00 01 */
#define TagNode 2 /* 00 10 */
#define TagLeaf 4 /* 01 00 */

#define NoError 0

#define find_last(x) find_last_linear(x)
#define reterr(x)                                                              \
  errno = (x);                                                                 \
  return nullptr;

typedef uint8_t Tag;

struct s_node {
  Tag tag;
  struct s_node *up;
  struct s_node *left;
  struct s_leaf *right;
  uint8_t path[256];
};

typedef struct s_node Node;

struct s_leaf {
  Tag tag;
  union u_tree *left;
  struct s_leaf *right;
  uint8_t key[128];
  uint8_t *value;
  size_t size;
};
typedef struct s_leaf Leaf;

union u_tree {
  Node n;
  Leaf l;
};
typedef union u_tree Tree;
