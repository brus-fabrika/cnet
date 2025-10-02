#pragma once

#include <sys/types.h>

struct StringMapNode_t {
    char* name;
    char* value;
};

typedef struct StringMapNode_t Node;

// node interface
Node* node_new(const char* name, const char* value);

Node* node_new_node(const Node* node);

const char* node_value(const Node* node);

const char* node_name(const Node* node);

void node_delete(Node* node);

void node_clear(Node* node); // delete content, keep the node


