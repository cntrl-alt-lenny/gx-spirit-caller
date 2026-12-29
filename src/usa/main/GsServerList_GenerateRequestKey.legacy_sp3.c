#include "../game/runtime_state.h"
#include "../game/server_browser.h"

void GsServerList_GenerateRequestKey(GsServerList *list) {
    int i;
    int parity;

    list->challenge[0] = rand() % 93 + 33;
    parity = 0;
    for (i = 1; i < (int)sizeof(list->challenge); i++) {
        parity = parity ^ ((i ^ (signed char)list->challenge[i - 1]) & 1) ^ (list->challenge[0] & 1) ^
                 ((signed char)list->challenge[0] < 79 ? 1 : 0) ^
                 ((signed char)list->challenge[i - 1] < (signed char)list->challenge[0] ? 1 : 0);
        list->challenge[i] = rand() % 93 + 33;
        if ((parity != 0 && (list->challenge[i] & 1) == 0) ||
            (parity == 0 && (list->challenge[i] & 1) == 1)) {
            list->challenge[i]++;
        }
    }
}
