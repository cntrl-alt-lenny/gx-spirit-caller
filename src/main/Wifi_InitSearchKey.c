#include "game/search_key.h"

extern int STD_CopyLString(char *dst, const char *src, int size);

void Wifi_InitSearchKey(SearchKey *key, const char *src, int value) {
    key->isUsed = 1;
    key->id = 0;
    key->isText = 0;
    STD_CopyLString(key->name, src, 0xf);
    key->name[15] = 0;
    key->value = value;
}
