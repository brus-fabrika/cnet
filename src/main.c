#include <stdio.h>
#include <stdlib.h>

#include "server.h"

#define DEFAULT_HTTP_PORT 8080

int main(int argc, char* argv[]) {

    printf("Starting cnet http server on port %d\n", DEFAULT_HTTP_PORT);
    Server* server = server_http_new(NULL, DEFAULT_HTTP_PORT);
    
    printf("Server on port %d started\n", server->port);
    server->launch(server);
   
    printf("Stoping cnet http server on port %d\n", server->port);
    server_close(server);

    return EXIT_SUCCESS;
}


