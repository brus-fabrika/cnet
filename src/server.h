#include <netinet/in.h>
#include <stdint.h>

struct Server {
    int socket_fd;
    int socket_family;
    int socket_type;
    int socket_protocol;
    struct sockaddr_in socket_address; 
    uint16_t port;
};

struct Server* server_new(
        int socket_family,
        int socket_type,
        int socket_protocol,
        in_addr_t socket_addr,
        in_port_t socket_port);

struct Server* server_http_new(const char* addr, uint16_t port);
void server_close(struct Server* server);
