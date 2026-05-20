/* tree.h */

#define _GNU_SOURCE

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/wait.h>

#include <assert.h>
#include <errno.h>

#include <fcntl.h>
#include <sys/resource.h>

#define ExampleFile		"./wl.txt"
#define ExampleFile2  "./wl.searches.txt"

#define TagRoot 1 /* 00 01 */
#define TagNode 2 /* 00 10 */
#define TagLeaf 4 /* 01 00 */

#define NoError 0

#define find_last(x)		find_last_linear(x)
#define find_leaf(x,y)			find_leaf_linear(x,y)
#define find_node(x)		find_node_linear(x)
#define lookup(x, y)		lookup_linear(x, y)

#define reterr(x)    \
  errno = (x);       \
  return nullptr;

#define Print(x)										\
		zero(buf, 256);									\
		snprintf((char *)buf, 256, "%s", ((char *)x));					\
		size = (uint16_t)strlen((char *)buf);			\
		if (size)										\
			write(fd, (char *)buf, size);				
 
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

uint8_t* indent(uint16_t);
void print_tree(int, Tree*);
static void zero(uint8_t*, uint16_t);
Leaf *find_leaf_linear(uint8_t *, uint8_t *);
Node *find_node_linear(uint8_t *);
uint8_t *lookup_linear(uint8_t *, uint8_t *); 
Node *create_node(Node *, uint8_t*);
Leaf *find_last_linear(Node *);
Leaf *create_leaf(Node *, uint8_t*, uint8_t*, uint16_t); 
Tree *example_tree(void);
uint32_t example_searches(void);
uint8_t *example_path(uint8_t); 
uint32_t example_leaves(void);
uint8_t *example_duplicate(uint8_t*);
// int main(void);
