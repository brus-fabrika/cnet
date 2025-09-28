#pragma once

#include <sys/types.h>
struct Response_t {
    ssize_t data_size;
    char* data;
};

typedef struct Response_t Response;

Response* create_response();
Response* create_test_response();
void delete_response(Response* response);
