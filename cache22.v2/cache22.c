/* cache22.c */
#include "cache22.h"

bool scontinuation;
bool ccontinuation;

Tree root2 = {
	.n = {
		.tag = (TagRoot | TagNode),
		.up = (Node *)&root2,
		.left = 0,
		.right = 0,
		.path = "/"
	}
};

Node *find_node2(uint8_t *path)
{
	Node *p, *ret;

	for (ret = (Node *)0, p = (Node *)&root2; p; p=p->left) {
		if (!strcmp((char *)p->path, (char *)path)) {
			ret = p;
			break;
		}
	}

	return ret;
}

CmdHandler handlers[] = {
	{(uint8_t *)"hello", handle_hello},
	{(uint8_t *)"print", handle_print},
	{(uint8_t *)"set", handle_set}
	// {(uint8_t *)"get", handle_get}
};

Callback getcmd(uint8_t* cmd) {
	Callback cb;
	uint16_t n, arrlen;

	if (sizeof(handlers) < 16)
		return 0;
	
	cb = 0;
	arrlen = (sizeof(handlers) / 16);
	for (n=0; n<arrlen; n++) 
		if (!strcmp((char *)cmd, (char *)handlers[n].cmd)) {
			cb = handlers[n].handler;
			break;
		}
	

	return cb;
}

uint32_t handle_hello(Client *cli, uint8_t *folder, uint8_t *args)
{
	dprintf(cli->s, "hello '%s'\n", folder);

	return 0;
}

uint32_t handle_print(Client *cli, uint8_t *folder, uint8_t *args)
{
	dprintf(cli->s, "Printing tree\n");
	print_tree(cli->s, &root2);

	return 0;
}

uint32_t handle_set(Client *cli, uint8_t *folder, uint8_t *args)
{
	dprintf(cli->s, "Setting Value...\n");
	
	// first check if node exists
	Node *n = find_node2(folder);
	if (n) {
		dprintf(cli->s, "%p", n);
		dprintf(cli->s, "Node found, creating leaf and storing value...\n");
	} else {
		dprintf(cli->s, "Node not found, creating node...\n");
	}


	// extract leaf and set value

	return 0;
}


static void zero(uint8_t *buf, uint16_t size) 
{
	uint8_t *p;
	uint16_t n;

	for (n=0, p=buf; n<size; n++, p++)
		*p=0;

	return;
}


void childloop(Client *client) 
{
	uint8_t buf[256];
	uint8_t *p, *f;
	uint8_t cmd[256], folder[256], args[256];
	uint16_t n;
	Callback cb;

	// initialize the buf, folder, args to '\0'
	zero(buf, 256);						
	zero(folder, 256);
	zero(args, 256);

	// write(client->s, "Hey\n", 4);
	// exit(0);

	read(client->s, (char *)buf, 255);
	n = (uint16_t)strlen((char *)buf);
	if (n > 254) n = 254;

	// select /Users/saswat
	// create /Users/login
	// insert /Users/saswat dafjeoqsafkl

	for (p=buf; (*p) && (n--) && (*p!=' ') && (*p!='\n') && (*p!='\r'); p++);

	if (!(*p) || (!n)) {
		strncpy((char *)cmd, (char *)buf, 255);
		goto done;
	} else if ((*p == '\n')
			|| (*p == '\r')) {
		*p = 0;
		strncpy((char *)cmd, (char *)buf, 255);
		goto done;
	} else if ((*p==' ')) {
		*p = 0;
		strncpy((char *)cmd, (char *)buf, 255);
	}
	
	
	for (p++, f=p; (*p) && (n--) && (*p!=' ') && (*p!='\n') && (*p!='\r'); p++);

	if (!(*p) || (!n)) {
		strncpy((char *)folder, (char *)f, 255);
		goto done;
	} else if ((*p==' ') 
			|| (*p == '\n')
			|| (*p == '\r')) {
		*p = 0;
		strncpy((char *)folder, (char *)f, 255);
	}
	
	p++;
	if (*p) {
		strncpy((char *)args, (char *)p, 255);
		for (p=args; (
			(*p)
			&& (*p != '\n')
			&& (*p != '\r') 
		); p++);
		*p =0;
	}

	done:
		dprintf(client->s, "\ncmd:\t%s\n", cmd);
		dprintf(client->s, "folder:\t%s\n", folder);
		dprintf(client->s, "args:\t%s\n", args);

		cb = getcmd(cmd);
		if (!cb) {
			dprintf(client->s, "\n400 command not found:%s\n", cmd);
			return;
		} else {
			cb(client, folder, args);
			return;
		}
	
	return;
}

void mainloop(int s)
{
	struct sockaddr_in cli;
	uint32_t len;
	int scli;
	char *ip;
	uint16_t port;
	Client *client;
	pid_t pid;

	scli = accept(s, (struct sockaddr *)&cli, &len);
	if (scli < 0) {
		sleep(1);
		return;
	}

	port = (uint16_t)htons((int)cli.sin_port);
	ip = inet_ntoa(cli.sin_addr);

	printf("Connection from %s:%d\n", ip, port);

	client = (Client *)malloc(sizeof(struct s_client));
	assert(client);

	zero((uint8_t *)client, sizeof(struct s_client));
	client->s = scli;
	client->port = port;
	strncpy(client->ip, ip, 15);

	pid = fork();
	if (pid) {
		// parent 
		free(client);
		return;
	} else {
		// child process
		dprintf(scli, "100 Connected to Cache22 Server\n");
		ccontinuation = true;
		while (ccontinuation)
			childloop(client);

		close(scli);
		free(client);

		return;
	}


	return;
}

int initserver(uint16_t port) 
{
	struct sockaddr_in sock;
	int s;

	sock.sin_family = AF_INET;
	sock.sin_port = htons(port);
	sock.sin_addr.s_addr = inet_addr(HOST);

	s = socket(AF_INET, SOCK_STREAM, 0);
	assert(s > 0);

	errno = 0;
	if (bind(s, (struct sockaddr *)&sock, sizeof(sock)))
		assert_perror(errno);

	errno = 0;
	if (listen(s, 20))
		assert_perror(errno);

	printf("Server listening on %s:%d\n", HOST, port);
	return s;
}

int main(int argc, char *argv[]) 
{
	int s;
	char *sport;
	uint16_t port, size;
	uint8_t *key, *value;

	Node *n, *n1, *n2, *n3;
	Leaf *l1, *l2;

	n = create_node((Node *)&root2, (uint8_t *)"/Users/");
	n1 = create_node(n, (uint8_t *)"/Users/Max");
	n2 = create_node(n1, (uint8_t *)"/Users/Jon");
	printf("%p\n%p\n%p\n", n, n1, n2);

	key = (uint8_t*)"jonas";
	value = (uint8_t*)"abc1129aa";
	size = (uint16_t)strlen((char *)value);


	l1 = create_leaf(n2, key, value, size);

	key = (uint8_t*)"john";
	value = (uint8_t*)"dkdaf1223da";
	size = (uint16_t)strlen((char *)value);
	
	l2 = create_leaf(n2, key, value, size);
	print_tree(1, &root2);

	n3 = find_node2((uint8_t *)"/Users/Jon/john");
	printf("%p\n", n3);

	// Callback x;
	// x = getcmd((uint8_t*)"hello");
	// printf("%p\n", x);

	// x = getcmd((uint8_t*)"helslo");
	// printf("%p\n", x);
	// return 0;

	if (argc < 2)
		sport = PORT;
	else 
		sport = argv[1];
		
	port = (uint16_t)atoi(sport);

	s = initserver(port);
	scontinuation = true;
	while (scontinuation) {
		mainloop(s);
	}

	printf("Shutting down...\n");
	close(s);


	return 0;
}


#pragma GCC diagnostic pop