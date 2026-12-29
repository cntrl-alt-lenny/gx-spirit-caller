#include <nitro/os_format.h>

#include "../game/script_names.h"

extern char gStoreCommonScriptPathFormat[];
extern char gStoreScriptPathFormat[];
extern int Store_GetClerk(void);

void Store_GetScriptPath(int script, char *path) {
    struct {
        ClerkTable header;
        ScriptTable table;
    } local;
    int clerk = Store_GetClerk();

    local.header = gStoreClerkNames;
    local.table = gStoreScriptNames;
    if (script == 0) {
        OS_SPrintf(path, gStoreCommonScriptPathFormat, local.table.w[script]);
    } else {
        int offset = (clerk == 3) ? 10 : 0;

        OS_SPrintf(path, gStoreScriptPathFormat, local.header.w[clerk - 1], local.table.w[script + offset]);
    }
}
