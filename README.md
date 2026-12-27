# hfiles
List of .h files for C

* [base.h](base.h): common definitions for memory management, types, booleans.
* [hashmap.h](hashmap.h): implementation of hashmaps (map_make, map_set, map_get ...).
* [cli.h](cli.h): cli utility for rich argparse on commands / key-value arguments.

### Examples

#### hashmap

```c

    map map = map_make(MapStr).map;

    map_set_str(&map, "host", "localhost");
    map_set_str(&map, "port", "8000");

    printf("%s = %s\n%s = %s\n",
        "host", map_get_str(map, "host").v,
        "port", map_get_str(map, "port").v
     );

    map_free(&map);

```
