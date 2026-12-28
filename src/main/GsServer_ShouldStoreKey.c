#include <runtime/string_compare.h>

typedef struct {
    char *s[2];
} pair_020688fc_t;

extern pair_020688fc_t gGsServerUnstoredKeys;

int GsServer_ShouldStoreKey(char *str) {
    pair_020688fc_t list = gGsServerUnstoredKeys;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (strcmp(str, list.s[i]) == 0) {
            return 0;
        }
    }
    return 1;
}
