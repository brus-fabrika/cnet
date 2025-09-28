#pragma once

#include <netinet/in.h>
#include <stdint.h>

#include "response.h"

struct Server_t {
    int socket_fd;
    int socket_family;
    int socket_type;
    int socket_protocol;
    struct sockaddr_in socket_address; 
    uint16_t port;

    void (*launch)(const struct Server_t*);
};

typedef struct Server_t Server;

Server* server_new(
        int socket_family,
        int socket_type,
        int socket_protocol,
        in_addr_t socket_addr,
        in_port_t socket_port);

Server* server_http_new(const char* addr, uint16_t port);
void server_close(Server* server);

void launch(const Server* server);

void send_response(int client, const Response* response);
