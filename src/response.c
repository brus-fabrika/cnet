#include "response.h"

#include <stdlib.h>
#include <string.h>

#define TEST_RESPONSE "HTTP/1.1 200 OK\r\n"     \
                        "Content-Type: text/html; charset=UTF-8\r\n\r\n"\
                        "<!DOCTYPE html>\r\n"   \
                        "<html><head>"          \
                        "<title>Testing Basic HTTP-SERVER</title>\r\n"\
                        "</head>\r\n"           \
                        "<body><h1>Test HTTP Server</h1>\r\n" \
                        "</body></html>\r\n"

Response* create_response()
{
    return NULL;
}

Response* create_test_response()
{
    Response* response = (Response*)malloc(sizeof(Response));
    response->data_size = strlen(TEST_RESPONSE);
    response->data = (char*)malloc(sizeof(char) * response->data_size + 1);
    
    memcpy(response->data, TEST_RESPONSE, response->data_size);
    response->data[response->data_size] = 0;

    return response;
}

void delete_response(Response* response)
{
    if (!response) {
        return;
    }

    free(response->data);
    free(response);
}


