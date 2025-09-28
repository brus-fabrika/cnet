#pragma once

struct Request_t {

};

typedef struct Request_t Request;

Request* parse_request(const char* buffer);
void delete_request(Request* request);
