/* cache.h */
#define _GNU_SOURCE
#ifndef CACHE22
#define CACHE22

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <assert.h>
#include <errno.h>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "tree.h"

#pragma GCC diagnostic ignored "-Wstringop-truncation"
#pragma GCC diagnostic push

#define HOST	"127.0.0.1"
#define PORT	"10101"



struct s_client {
	int s;
	
	// 212.212.212.212\0
	char ip[16];
	uint16_t port;
};
typedef struct s_client Client;

typedef uint32_t (*Callback)(Client*, uint8_t*, uint8_t*);

struct s_cmdhandler {
	uint8_t* cmd;
	Callback handler;
};
typedef struct s_cmdhandler CmdHandler;

uint32_t handle_hello(Client *cli, uint8_t *folder, uint8_t *args);
uint32_t handle_print(Client *cli, uint8_t *folder, uint8_t *args);
uint32_t handle_get(Client *cli, uint8_t *folder, uint8_t *args);
uint32_t handle_set(Client *cli, uint8_t *folder, uint8_t *args);
void zero(uint8_t*, uint16_t);
void childloop(Client *);
void mainloop(int);
int initserver(uint16_t);
int main(int, char**);

#endif

