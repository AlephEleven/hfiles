#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base.h"
#include "hashmap.h"



typedef enum {
    CliI32,
    CliStr,
    CliBool
} CliVariableType;

typedef struct {
    CliVariableType type;
    str k;
    union {
        i32 i32;
        str str;
        b32 bool;
    } v;
    union {
        i32 i32;
        str str;
        b32 bool;
    } notset;
    str desc;
    b32 required;
} CliVariable;

typedef struct {
    void* cmd;
    str title;
    str desc;
} CliCmd;

typedef struct {
    str _entrypoint;

    str _calledcmd;
    str helpcmd;
    
    u8 var_count;
    CliVariable* vars;

    u8 cmd_count;
    CliCmd* cmds;
    
    str title;
    str desc;
} Cli;

typedef enum {
    CliSuccess,
    CliMissingRequiredVariableErr,
    CliBadI32Err,
    CliBadBoolErr,
    CliErr
} CliError;

typedef struct {
    str calledcmd;
    CliError err;
} CliArgParseResult;

CliArgParseResult _cli_arg_parse(map* map, i32 argc, str* argv);
CliError _cli_populate_from_argmap(Cli* cli, map map);
CliError cli_parse(Cli* cli, i32 argc, str* argv);


CliArgParseResult _cli_arg_parse(map* map, i32 argc, str* argv) {
    CliArgParseResult res;
    b32 hascmd = false;
    for(i32 i = 1; i < argc; i++) {
        str lh = argv[i];
        str rh = strchr(lh, '=');

        if (rh == NULL) {
            res.calledcmd = lh;
            hascmd = true;
            continue;
        }
        *rh = '\0';
        rh++;
        MapError merr = map_set_str(map, lh, rh);
        if (merr) {
            res.err = CliErr;
            res.calledcmd = NULL;
            return res;
        }
    }

    if (!hascmd) {
        res.calledcmd = NULL;
    }
    res.err = CliSuccess;
    return res;
}

CliError _cli_populate_from_argmap(Cli* cli, map map) {
    for (i32 i = 0; i < cli->var_count; i++) {
        CliVariable var = cli->vars[i];
        MapGetStrResult var_v = map_get_str(map, var.k);
        if (var_v.err && var.required) {
            return CliMissingRequiredVariableErr;
        }
        switch (var.type) {
            case CliStr:
                {
                    if(var_v.err) {
                        cli->vars[i].v.str = var.notset.str;
                        continue;
                    }
                    cli->vars[i].v.str = var_v.v; 
                    break;
                }
            case CliI32:
                {
                    if(var_v.err) {
                        cli->vars[i].v.i32 = var.notset.i32;
                        continue;
                    }
                    i32 var_v_i32;
                    if( !(var_v_i32 = atoi(var_v.v)) && strcmp(var_v.v, "0") ) {
                        return CliBadI32Err;
                    }
                    cli->vars[i].v.i32 = var_v_i32;
                    break;
                }
            case CliBool:
                {
                    if(var_v.err) {
                        cli->vars[i].v.bool = var.notset.bool;
                        continue;
                    }
                    b32 var_v_b32;
                    if ((var_v_b32 = (!strcmp(var_v.v, "true") | ((!strcmp(var_v.v, "false")) << 1)) ) ) {
                        cli->vars[i].v.bool = (var_v_b32 == 2) ? 0 : 1;
                    }
                    else {
                        return CliBadBoolErr;
                    }
                    break;
                }
        }

    }
    return CliSuccess;
}

CliError cli_parse(Cli* cli, i32 argc, str* argv) { 
    MapMakeResult res_mm = map_make(MapStr);
    if (res_mm.err) {
        return CliErr;
    }

    CliArgParseResult res_ap = _cli_arg_parse(&res_mm.map, argc, argv);
    if (res_ap.err) {
        return res_ap.err;
    }

    cli->_entrypoint = argv[0];
    cli->_calledcmd = res_ap.calledcmd;

    CliError err;
    if ((err =_cli_populate_from_argmap(cli, res_mm.map))) {
        return err;
    }

    map_free(&res_mm.map);
    return CliSuccess;
}


