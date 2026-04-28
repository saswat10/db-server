/* tree.c */

#include "tree.h"
#include <string.h>

Tree root = {
	.n = {
		.tag = (TagRoot | TagNode),
		.up = (Node *)&root,
		.left = 0,
		.right = 0,
		.path = "/"
	}
};

void zero(uint8_t *str, uint16_t size)
{
	uint8_t *p;
	uint16_t n;
	
	for(n = 0, p=str; n < size; p++, n++)
		*p = 0;

	return;
}

Node *create_node(Node *parent, uint8_t *path)
{
	Node *n;
	uint16_t size;

	assert(parent);
	size = sizeof(struct s_node);
	n = (Node *)malloc(size);
	zero((uint8_t *)n, size);

	parent->left = n;
	n->tag = TagNode;
	n->up = parent;
	strncpy((char *)n->path, (char *)path, 255);

	return n;
}

Leaf *find_last_linear(Node *parent)
{
	Leaf *l;

	errno = NoError;
	assert(parent);

	if(!parent->right) 
		reterr(NoError);

	for(l = parent->right; l->right; l = l->right);
	assert(l);

	return l;
}

Leaf *create_leaf(Node *parent, uint8_t *key, uint8_t *value, uint16_t count)
{
	Leaf *l, *newLeaf;
	size_t size;

	assert(parent);
	l = find_last(parent);

	size = sizeof(struct s_leaf);
	newLeaf = (Leaf *)malloc(size);
	assert(newLeaf);

	if(!l)
		parent->right = newLeaf;
		// directly connected
	else 
		l->right = newLeaf;
		// l is a leaf

	zero((uint8_t *)newLeaf, size);
	newLeaf->tag = TagLeaf;
	newLeaf->left = (!l) ? (Tree *)parent : (Tree *)l;

	strncpy((char *)newLeaf->key, (char *)key, 127);
	
	newLeaf->value = (uint8_t *)malloc(count);
	zero(newLeaf->value, count);
	assert(newLeaf->value);
	strncpy((char *)newLeaf->value, (char *)value, count); 

	newLeaf->size = count;

	return newLeaf;

// NODE -- leaf1 -- leaf2 -- leaf3 -- leaf4	
}


int main()
{
	printf("%p\n", (void *) &root);
	Node *n, *n2;
	Leaf *l1, *l2;
	uint8_t *key, *value;
	uint16_t size;

	n = create_node((Node *)&root, (uint8_t*)"/Users");
	assert(n);

	n2 = create_node(n, (uint8_t*)"/Users/login");
	assert(n2);

	key = (uint8_t*)"jonas";
	value = (uint8_t*)"abc1129aa";
	size = (uint16_t)strlen((char *)value);


	l1 = create_leaf(n2, key, value, size);
	assert(l1);

	key = (uint8_t*)"john";
	value = (uint8_t*)"dkdaf1223da";
	size = (uint16_t)strlen((char *)value);

	l2 = create_leaf(n2, key, value, size);
	assert(l2);

	printf("%s\n", l2->value);
	printf("%p %p\n", n, n2);
	free(l2);
	free(l1);
	free(n2);
	free(n);

	return 0;
}
