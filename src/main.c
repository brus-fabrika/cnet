#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <string.h>

#include "server.h"

#define DEFAULT_HTTP_PORT 8080
#define BUFFER_SIZE 4098

#define TEST_RESPONSE "HTTP/1.1 200 OK\r\n"     \
                        "Content-Type: text/html; charset=UTF-8\r\n\r\n"\
                        "<!DOCTYPE html>\r\n"   \
                        "<html><head>"          \
                        "<title>Testing Basic HTTP-SERVER</title>\r\n"\
                        "</head>\r\n"           \
                        "<body><h1>Test HTTP Server</h1>\r\n" \
                        "</body></html>\r\n"


int main(int argc, char* argv[]) {

    printf("Starting cnet http server on port %d\n", DEFAULT_HTTP_PORT);
    struct Server* server = server_http_new(NULL, DEFAULT_HTTP_PORT);
    
    printf("Server on port %d started\n", server->port);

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

        write(new_socket, TEST_RESPONSE, strlen(TEST_RESPONSE));
        close(new_socket);
    }
    
    printf("Stoping cnet http server on port %d\n", server->port);
    server_close(server);

    return EXIT_SUCCESS;
}
