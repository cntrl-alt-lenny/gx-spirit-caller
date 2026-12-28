#include <nitro/os_format.h>

typedef struct {
    int w[3];
} ClerkTable;

typedef struct {
    int w[20];
} ScriptTable;

extern char gStoreClerkNames[];
extern char gStoreScriptNames[];
extern char gStoreCommonScriptPathFormat[];
extern char gStoreScriptPathFormat[];
extern int Store_GetClerk(void);

void Store_GetScriptPath(int script, char *path) {
    struct {
        ClerkTable header;
        ScriptTable table;
    } local;
    int clerk = Store_GetClerk();

    local.header = *(ClerkTable *)gStoreClerkNames;
    local.table = *(ScriptTable *)gStoreScriptNames;
    if (script == 0) {
        OS_SPrintf(path, gStoreCommonScriptPathFormat, local.table.w[script]);
    } else {
        int offset = (clerk == 3) ? 10 : 0;

        OS_SPrintf(path, gStoreScriptPathFormat, local.header.w[clerk - 1], local.table.w[script + offset]);
    }
}
