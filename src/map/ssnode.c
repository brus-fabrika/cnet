#include <stdlib.h>
#include <string.h>

#include "ssnode.h"

Node* node_new(const char* name, const char* value)
{
    Node* node = malloc(sizeof(Node));

    const size_t name_len = strlen(name) + 1;
    node->name = malloc(name_len);
    memcpy(node->name, name, name_len);
    
    if (value) {
        const size_t value_len = strlen(value) + 1;
        node->value = malloc(value_len);
        memcpy(node->value, value, value_len);
    } else {
        node->value = malloc(1);
        node->value[0] = '\0';
    }

    return node;
}

Node* node_new_node(const Node* src_node)
{
    if (!src_node) {
        return nullptr;
    }

    return node_new(src_node->name, src_node->value);

}

const char* node_value(const Node* node)
{
    if (!node) {
        return nullptr;
    }

    return node->value;
}

const char* node_name(const Node* node)
{
    if (!node) {
        return nullptr;
    }

    return node->name;
}

void node_clear(Node* node)
{
    free(node->value);
    node->value = nullptr;
    free(node->name);
    node->name = nullptr;
}

void node_delete(Node* node)
{
    node_clear(node);
    free(node);
    node = nullptr;
}


