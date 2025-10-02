#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>

#include "server.h"
#include "map/ssmap.h"
#include "response.h"

#define BUFFER_SIZE 4098

Server* server_new(
        int socket_family,
        int socket_type,
        int socket_protocol,
        in_addr_t socket_addr,
        in_port_t socket_port)
{
    Server* server = (Server*)malloc(sizeof(Server));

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
    server->launch = launch;

    return server;
}

Server* server_http_new(const char* addr, uint16_t port)
{
    //struct Server* server;

    return server_new(AF_INET, SOCK_STREAM, 0, INADDR_ANY, port);
}


void server_close(Server* server)
{
    if (!server) {
        return;
    }

    close(server->socket_fd);
    free(server);
}

void launch(const Server* server)
{
    while(1) {
        printf("Waiting for connection\n");
        const int addrlen = sizeof(server->socket_address);
        int new_socket = accept(server->socket_fd,
                                (struct sockaddr*)&server->socket_address,
                                (socklen_t*)&addrlen);
        // new connection
        printf("New connection established\n");
        char buffer[BUFFER_SIZE] = {0};
        ssize_t bytes_read = read(new_socket, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read >= 0) {
            buffer[bytes_read] = '\0';
            puts(buffer);
        } else {
            printf("Error reading from connected socket\n");
        }
        
        Response* response = create_test_response();

        if (response->headers) {
            for (size_t i = 0; i < response->headers->size; ++i) {
                const Node* oneHeader = ssmap_node_n(response->headers, i);
                printf("%s: %s\n", oneHeader->name, oneHeader->value);
            }
        }

        printf("%s\n", response->data);

        send_response(new_socket, response);

        delete_response(response);
        close(new_socket);
    }
}

void send_response(int client, const Response* response)
{
    if (!response) {
        return;
    }

    printf("Writing reponse to client:\n%s\n", response->data);

    write(client, response->data, response->data_size);
}

///
