#include <stdlib.h>
#include <string.h>
#include "base.h"

#define MAP_CAPACITY 100000

typedef enum {
    MapI32,
    MapStr
} MapValueType;

typedef struct { 
    MapValueType type;
    u64 cap;
    union {
        i32* i32;
        str* str;
    } _table;
} map;

typedef enum {
    MapSuccess,
    MapErr,
    MapKeyNotFoundErr,
    MapTypeMismatchErr
} MapError;

typedef struct {
    MapValueType type;
    union {
        i32 i32;
        str str;
    } item;
} MapValueItem;

typedef struct {
    map map;
    MapError err;
} MapMakeResult;

typedef struct {
    u64 hash;
    MapError err;
} MapHashResult;

typedef struct {
    MapValueItem v;
    MapError err;
} MapGetResult;

typedef struct {
    str v;
    MapError err;
} MapGetStrResult;

typedef struct {
    i32 v;
    MapError err;
} MapGetI32Result;


MapMakeResult map_make(MapValueType type);
MapHashResult _map_hash(map map, str k);

MapError map_set(map* map, str k, MapValueItem v);
MapError map_set_str(map* map, str k, str v);
MapError map_set_i32(map* map, str k, i32 v);

MapGetResult map_get(map map, str k);
MapGetStrResult map_get_str(map map, str k);
MapGetI32Result map_get_i32(map map, str k);

void map_free(map* map);

MapMakeResult map_make(MapValueType type) {
    MapMakeResult res;
    u64 cap = MAP_CAPACITY;
    map m = { .type = type, .cap = cap };
    switch(type) {
        case MapI32: 
            {
                m._table.i32 = malloc(cap*sizeof(i32));
                memset(m._table.i32, 0, cap);
                break;
            }
        case MapStr:
            {
                m._table.str = calloc(cap, sizeof(str));
                memset(m._table.str, 0, cap);
                break;
            }
    }

    res.err = MapSuccess;
    res.map = m;

    return res;
}

MapHashResult _map_hash(map map, str k) {
    u64 hash = 0;
    for(u32 i = 0; i < strlen(k); i++) {
        hash += k[i];
    }
    hash = hash % map.cap;

    MapHashResult res = {.hash = hash, .err = MapSuccess};
    return res;
}

MapError map_set(map* map, str k, MapValueItem v) {
    MapHashResult h = _map_hash(*map, k);
    if (h.err) {
        return h.err;
    }
    u64 hash = h.hash;

    switch(map->type) {
        case MapI32:
            {
                map->_table.i32[hash] = v.item.i32;
                break;
            }
        case MapStr:
            {
                map->_table.str[hash] = v.item.str;
                break;
            }
    }

    return MapSuccess;
}

MapError map_set_str(map* map, str k, str v) {
    if (map->type != MapStr) {
        return MapTypeMismatchErr;
    }

    MapValueItem vv = {.type = MapStr, .item.str = v,};
    return map_set(map, k, vv);
}

MapError map_set_i32(map* map, str k, i32 v) {
    if (map->type != MapI32) {
        return MapTypeMismatchErr;
    }

    MapValueItem vv = {.type = MapStr, .item.i32 = v,};
    return map_set(map, k, vv);
}

MapGetResult map_get(map map, str k) {
    MapGetResult res;
    MapHashResult h = _map_hash(map, k);
    if (h.err) {
        res.err = h.err;
        return res;
    }
    u64 hash = h.hash;

    switch(map.type) {
        case MapI32:
            {
                res.v.item.i32 = map._table.i32[hash];
                break;
            }
        case MapStr:
            {
                str v = map._table.str[hash];
                if (v == NULL) {
                    res.err = MapKeyNotFoundErr;
                    return res;
                }
                res.v.item.str = v;
                break;
            }
    }

    res.err = MapSuccess;
    return res;
}

void map_free(map* map) {
    switch(map->type) {
        case MapI32:
            {
                free(map->_table.i32);
                map->_table.i32 = NULL;
                break;
            }
        case MapStr:
            {
                free(map->_table.str);
                map->_table.str = NULL;
                break;
            }
    }
    map->cap = 0;
}

MapGetStrResult map_get_str(map map, str k) {
    MapGetStrResult res;
    if (map.type != MapStr) {
        res.err = MapTypeMismatchErr;
        return res;
    }

    MapGetResult resp = map_get(map, k);
    res.v = resp.v.item.str;
    res.err = resp.err;

    return res;
}

MapGetI32Result map_get_i32(map map, str k) {
    MapGetI32Result res; 
    if (map.type != MapI32) {
        res.err = MapTypeMismatchErr;
        return res;
    }

    MapGetResult resp = map_get(map, k);
    res.v = resp.v.item.i32;
    res.err = resp.err;

    return res;
}
