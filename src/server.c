#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>

#include "server.h"

struct Server* server_new(
        int socket_family,
        int socket_type,
        int socket_protocol,
        in_addr_t socket_addr,
        in_port_t socket_port)
{
    struct Server* server = (struct Server*)malloc(sizeof(struct Server));

    int server_fd = socket(socket_family, socket_type, socket_protocol);

    // create server socket
    if (server_fd < 0) {
        perror("Create socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;

    // config socket
    addr.sin_family = socket_family;
    addr.sin_addr.s_addr = socket_addr;
    addr.sin_port = htons(socket_port);

    // bind socket to address
    if (bind(server_fd,
            (struct sockaddr*) &addr,
            sizeof(addr)) < 0) {
        perror("Bind socket failed");
        exit(EXIT_FAILURE);
    } 

    // start listen socket
    if (listen(server_fd, 10) < 0) {
        perror("Listen socket failed");
        exit(EXIT_FAILURE);
    }

    server->socket_address = addr;
    server->socket_fd = server_fd;
    server->port = socket_port;

    return server;
}

struct Server* server_http_new(const char* addr, uint16_t port)
{
    //struct Server* server;

    return server_new(AF_INET, SOCK_STREAM, 0, INADDR_ANY, port);
}


void server_close(struct Server* server)
{
    close(server->socket_fd);
    free(server);
}

