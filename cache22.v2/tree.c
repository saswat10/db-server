/* tree.c */

#include "tree.h"

Tree root = {
	.n = {
		.tag = (TagRoot | TagNode),
		.up = (Node *)&root,
		.left = 0,
		.right = 0,
		.path = "/"
	}
};

void print_tree(int fd, Tree *_root)
{
	uint8_t indentation;
	uint8_t buf[256];
	uint16_t size;
	Node *n;
	Leaf *l, *last;

	indentation = 0;
	for (n = (Node *)_root; n; n=n->left) {
		Print(indent(indentation++));	
		Print(n->path);
		Print("\n");
		if (n->right) {
			last = find_last(n);
			if(last) {
				for(l = last; (Node *)l != n; l= (Leaf *)l->left) {
					Print(indent(indentation));
					Print(n->path);
					Print("/");
					Print(l->key);
					Print(" -> '");
					write(fd, (char *)l->value, (int)l->size);
					Print("'\n");
				}
			}
		}
	}

	return;
}

uint8_t* indent(uint16_t n)
{
	uint16_t i;
	static uint8_t buf[256];
	uint8_t *p;

	if(n < 1)
		return (uint8_t *)"";
	
	assert((n < 120));
	zero(buf, 256);

	for (i=0, p=buf; i<n; i++, p+=2)
		memcpy((char *)p,"  ", 2);

	return buf;
}
	

static void zero(uint8_t *str, uint16_t size)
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
	sprintf((char *)n->path, (char *)path, 255);

	return n;
}

Node *find_node(uint8_t *path)
{
	Node *p, *ret;

	for (ret = (Node *)0, p = (Node *)&root; p; p=p->left) {
		if (!strcmp((char *)p->path, (char *)path)) {
			ret = p;
			break;
		}
	}

	return ret;
}

Leaf *find_leaf_linear(uint8_t *path, uint8_t *key)
{
	Node *n;
	Leaf *l, *ret;

	n = find_node(path);
	
	if(n)
		for(ret = (Leaf *)0, l = n->right; l; l=l->right) {
			if (!strcmp((char *)l->key, (char *)key)) {
				ret = l;
				break;
			}
		}
	if(!n) 
		ret = (Leaf *)0;

	return ret;
}

uint8_t *lookup_linear(uint8_t *path, uint8_t *key) 
{
	Leaf *p;

	p = find_leaf(path, key);

	return (p) ?
		p->value:
		(uint8_t *)0;
}

Leaf *find_last_linear(Node *parent)
{
	Leaf *l;

	errno = NoError;
	assert(parent);

	if(!parent->right) 
		return (Leaf *)0;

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

Tree *example_tree()
{
	uint8_t c;
	Node *n, *parent;
	uint8_t path[256];
	uint32_t x;

	zero(path, 256);
	x = 0;

	for(n = (Node *)&root, c ='a'; c <= 'z'; c++){
		x = (uint32_t)strlen((char *)path);
		*(path + x++) = '/';
		*(path + x) = c;

		parent = n;
		n = create_node(parent, path);
	}

	return (Tree *)&root;
}

uint8_t *example_path(uint8_t path)
{
	uint32_t x;
	static uint8_t buf[256];
	uint8_t c;

	zero(buf, 256);
	for(c = 'a'; c <= path; c++) {
		x = (uint32_t)strlen((char *)buf);
		*(buf + x++) = '/';
		*(buf + x) = c;
	}

	return buf;
}

uint8_t *example_duplicate(uint8_t *str) 
{
	static uint8_t buf[256];
	uint16_t n, x;
	
	zero(buf, 256);
	strncpy((char *)buf, (char *)str, 255);
	n = (uint16_t)strlen((char *)buf);
	x = (n*2);
	if (x > 254)
		return buf;
	else
		strncpy((char *)buf+n, strdup((char *)buf), 255);

	return buf;
}

uint32_t example_leaves()
{
	// int fd;
	FILE *fd;
	uint32_t x, y;
	uint8_t *path, *val;
	uint8_t buf[256];
	Node *n;

	//fd = open(ExampleFile, O_RDONLY);
	fd = fopen(ExampleFile, "r");
	assert(fd);

	zero(buf, 256);
	y = 0;

	//while((x = read(fd, buf, 255)) > 0) {
	while (fgets((char *)buf, 255, fd)) {
		x = (uint32_t)strlen((char *)buf);
		*(buf+x-1) = 0;
		path = example_path(*buf);
		n = find_node(path);
		if (!n) {
			zero(buf, 256);
			continue;
		}

		val = example_duplicate(buf);
		#if 0		
		printf("node = '%s'\n", n->path);
		printf("buf = '%s'\n",buf );
		printf("val = '%s'\n", val);
		printf("len = '%d'\n", (uint16_t)strlen((char *)val));
		printf("\n");
		#endif
		create_leaf(n, buf, val, (uint16_t)strlen((char *)val));		
		y++;
		zero(buf, 256);
	}
	fclose(fd);
	return y;
}

uint32_t example_searches() 
{
	FILE *fd;
	uint8_t buf[64];
	uint8_t *path, *value;
	uint16_t size;
	uint32_t n;

	fd = fopen(ExampleFile2, "r");
	assert(fd);

	n = 0;
	zero(buf, 64);
	while (fgets((char *)buf, 63, fd)) {
		size = (uint16_t) strlen((char *)buf);
		assert(size);
		size--;
		buf[size] = 0;

		path = example_path(*buf);
		value = lookup(path, buf);
		if (value) {
			printf("%s -> '%s'\n", buf, value);
			fflush(stdout);
			n++;
		}
		zero(buf, 64);
	}
	fclose(fd);
	return n;
}

/*
int main() 
{
	Tree *example;
	uint32_t x;
	struct rusage usage;
	float duration;
	uint32_t y;

	example = example_tree();
	x = example_leaves();
	(void)x;
	(void)example;
	
	#if 0
	uint8_t *p = lookup((uint8_t *)"/a", (uint8_t *)"aardwolf");

	if (p)
		printf("'%s'\n", p);
	else 
		printf("No\n");
	#endif


	if (fork())
		wait(0);
	else {
		example_searches();
		exit(0);
	}
	// print_tree(1, example);

	y = getrusage(RUSAGE_CHILDREN, &usage);
	if (y) 
		perror("getrusage()");
	else {
		duration = usage.ru_utime.tv_sec + (float)(usage.ru_utime.tv_usec/1'000'000.00);
		printf("\nDuration:\t %.2f\n", duration);
		printf("\nret\t%d\n", y);
		printf("tv_sec\t%ld\n",usage.ru_utime.tv_sec);
		printf("tv_usec\t%ld\n",usage.ru_utime.tv_usec);
	}


	return 0;
}

*/
/*
int main()
{
	Noe *n, *n2;
	Leaf *l1, *l2, *l3;
	uint8_t *key, *value;
	uint16_t size;
	Node *test;
	Leaf *testLeaf;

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

	key = (uint8_t*)"lucy";
	value = (uint8_t*)"dkdadaf1223da";
	size = (uint16_t)strlen((char *)value);

	l3= create_leaf(n2, key, value, size);
	assert(l3);

	print_tree(1, &root);
	printf("%p\n", find_node((uint8_t *)"/User/logout"));
	test = find_node((uint8_t *)"/Users/login");
	printf("test = %p n2 = %p\n", test, n2);

	printf("%p\n", find_leaf((uint8_t *)"/Users/login", (uint8_t *)"joe"));
	printf("%p\n", find_leaf((uint8_t *)"/Users/logout", (uint8_t *)"jonas"));
	testLeaf = find_leaf((uint8_t *)"/Users/login", (uint8_t *)"lucy");
	printf("%p\n", testLeaf);


	uint8_t *t;
	t = lookup((uint8_t *)"/Ussers/login", (uint8_t *)"lucy");
	if (t) 
		printf("%s\n", t);
	else 
		printf("no\n");



	free(n2);
	free(n);

	return 0;
}
*/
