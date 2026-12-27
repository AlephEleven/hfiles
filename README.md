# hfiles
List of .h files for C

* [base.h](base.h): common definitions for memory management, types, booleans.
* [hashmap.h](hashmap.h): implementation of hashmaps (map_make, map_set, map_get ...).
* [cli.h](cli.h): cli utility for rich argparse on commands / key-value arguments.

### Examples

#### hashmap

Set/Get from a string hashmap.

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

### cli

Http server config built from Cli, argc/argv parsed via cli_parse(...)

```c
    Cli cli = {
        .helpcmd = "help",
        .title = "Local HTTP Server",
        .desc = "demo of cli parser for pulling host/port and booleans.",
        .var_count = 4,
        .vars = (CliVariable[]) {
            {
                .k = "Name",
                .desc = "Server name.",
                .type = CliStr,
                .required = true,
            },
            {
                .k = "host",
                .desc = "Host name.",
                .type = CliStr,
                .notset.str = "localhost",
            },
            {
                .k = "port",
                .desc = "Port number.",
                .type = CliI32,
                .notset.i32 = 8000,
            },
            {
                .k = "https_enabled",
                .desc = "Whether to use HTTPS",
                .type = CliBool,
                .notset.bool = true,
            }
        },
        .cmd_count = 1,
        .cmds = (CliCmd[]) {
            {
                .title = "help",
                .desc = "Displays available commands",
                .cmd = Help
            },
        }
    };

    CliError err = cli_parse(&cli, argc, argv);
    if (err) {
        printf("Found error in cli_parse: %d\n", err);
        return true;
    }

    printf("calledcmd=%s, entrypoint=%s\n", cli._calledcmd, cli._entrypoint);
    for(i32 i = 0; i < cli.var_count; i++) {
        CliVariable var = cli.vars[i];
        switch (var.type) {
            case CliStr: { printf("%s = %s\n", var.k, var.v.str); break; }
            case CliI32: { printf("%s = %d\n", var.k, var.v.i32); break; }
            case CliBool: { printf("%s = %d\n", var.k, var.v.bool); break; }
        }
    }
```

Run

```bash
./main help Name=test-server host=example.com port=6767
```
