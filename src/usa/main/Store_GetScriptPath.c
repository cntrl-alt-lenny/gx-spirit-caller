#include <nitro/os_format.h>

typedef struct {
    int w[3];
} ClerkTable;

typedef struct {
    int w[20];
} ScriptTable;

extern char data_020b58ec[];
extern char data_020b5a3c[];
extern char data_020c5b9c[];
extern char data_020c5bb0[];
extern int Store_GetClerk(void);

void Store_GetScriptPath(int script, char *path) {
    struct {
        ClerkTable header;
        ScriptTable table;
    } local;
    int clerk = Store_GetClerk();

    local.header = *(ClerkTable *)data_020b58ec;
    local.table = *(ScriptTable *)data_020b5a3c;
    if (script == 0) {
        OS_SPrintf(path, data_020c5b9c, local.table.w[script]);
    } else {
        int offset = (clerk == 3) ? 10 : 0;

        OS_SPrintf(path, data_020c5bb0, local.header.w[clerk - 1], local.table.w[script + offset]);
    }
}
