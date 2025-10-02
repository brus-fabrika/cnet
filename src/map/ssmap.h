#pragma once

#include <sys/types.h>
#include <unistd.h>

#include "ssnode.h"

typedef Node* NodePtr;

struct StringMap_t {
    size_t size;
    size_t capacity;
    NodePtr* values;
};

typedef struct StringMap_t StringMap;

// map interface
// empty map, default capacity (256?)
StringMap* ssmap_new();
// empty map of capacity n
StringMap* ssmap_n_new(size_t n);
// map from source map - TBD when needed
// StringMap* ssmap_new(const StringMap* src_map);
Node* ssmap_add(StringMap* map, const char* name, const char* value);
Node* ssmap_add_node(StringMap* map, Node* node);

Node* ssmap_delete_name(const StringMap* map, const char* name);
Node* ssmap_delete_node(const StringMap* map, const Node* node);
Node* ssmap_delete_index(const StringMap* map, size_t index);

// get node by its name (what to do if dublicates)
Node* ssmap_node_by_name(const StringMap* map, const char* node_name);
// get node by index
Node* ssmap_node_n(const StringMap* map, size_t index);
// get node name by index
const char* ssmap_node_name(const StringMap* map, size_t index);
// get node value by its name
const char* ssmap_node_value(const StringMap* map, const char* node_name);
// get node value by its index
const char* ssmap_node_index_value(const StringMap* map, size_t index);

