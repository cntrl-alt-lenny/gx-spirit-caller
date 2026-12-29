#include "../game/server_list.h"
#include <runtime/string_compare.h>

#include "../game/network_tables.h"

int GsServer_ShouldStoreKey(char *str) {
    UnstoredKeys list = gGsServerUnstoredKeys;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (strcmp(str, list.s[i]) == 0) {
            return 0;
        }
    }
    return 1;
}
