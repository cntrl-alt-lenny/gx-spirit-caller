#include <nitro/os_format.h>

typedef struct {
    int w[3];
} ClerkTable;

typedef struct {
    int w[20];
} ScriptTable;

extern char data_020b59e0[];
extern char data_020b5b30[];
extern char data_020c5c7c[];
extern char data_020c5c90[];
extern int Store_GetClerk(void);

void Store_GetScriptPath(int script, char *path) {
    struct {
        ClerkTable header;
        ScriptTable table;
    } local;
    int clerk = Store_GetClerk();

    local.header = *(ClerkTable *)data_020b59e0;
    local.table = *(ScriptTable *)data_020b5b30;
    if (script == 0) {
        OS_SPrintf(path, data_020c5c7c, local.table.w[script]);
    } else {
        int offset = (clerk == 3) ? 10 : 0;

        OS_SPrintf(path, data_020c5c90, local.header.w[clerk - 1], local.table.w[script + offset]);
    }
}
