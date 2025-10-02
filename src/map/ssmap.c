#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ssmap.h"
#include "ssnode.h"

// map interface

#define MAP_DEFAULT_SIZE 256

// empty map, default capacity
StringMap* ssmap_new()
{
    return ssmap_n_new(MAP_DEFAULT_SIZE);
}

// empty map of capacity n
StringMap* ssmap_n_new(size_t n)
{
    StringMap* str_map = malloc(sizeof(StringMap));
    
    str_map->values = malloc(n*sizeof(NodePtr));
    memset(str_map->values, 0, n);

    str_map->size = 0;
    str_map->capacity = n;

    return str_map;
}

// map from source map - TBD when needed
// StringMap* ssmap_new(const StringMap* src_map){}

Node* ssmap_add(StringMap* map, const char* name, const char* value)
{
    if (!map) {
        return nullptr;
    }

    return ssmap_add_node(map, node_new(name, value));
}

Node* ssmap_add_node(StringMap* map, Node* node)
{
    if (!map) {
        return nullptr;
    }

    if (map->size + 1 == map->capacity) {
        // todo: re-allocate and increase capacity
    }

    map->values[map->size++] = node;

    printf("added new node to list: [%s, %s]\n", map->values[map->size-1]->name, map->values[map->size-1]->value);

    return node;
}

Node* ssmap_delete_name(const StringMap* map, const char* name)
{
    assert(false && "Not Implemented");
    return nullptr;
}

Node* ssmap_delete_node(const StringMap* map, const Node* node)
{
    assert(false && "Not Implemented");
    return nullptr;
}

Node* ssmap_delete_index(const StringMap* map, size_t index)
{
    assert(false && "Not Implemented");
    return nullptr;
}

// get node by its name (what to do if dublicates)
Node* ssmap_node_by_name(const StringMap* map, const char* node_name)
{
    assert(false && "Not Implemented");
    return nullptr;
}

// get node by index
Node* ssmap_node_n(const StringMap* map, size_t index)
{
    if (!map || index >= map->size) {
        return nullptr;
    }

    return map->values[index];
}

// get node name by index
const char* ssmap_node_name(const StringMap* map, size_t index)
{
    assert(false && "Not Implemented");
    return nullptr;
}

// get node value by its name
const char* ssmap_node_value(const StringMap* map, const char* node_name)
{
    assert(false && "Not Implemented");
    return nullptr;
}

// get node value by its index
const char* ssmap_node_index_value(const StringMap* map, size_t index)
{
    assert(false && "Not Implemented");
    return nullptr;
}
