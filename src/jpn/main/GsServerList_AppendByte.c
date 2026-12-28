#include "../game/server_browser.h"

void GsServerList_AppendByte(unsigned char **cursor, int ch, int *counter) {
    **cursor = (unsigned char)ch;
    (*counter)++;
    (*cursor)++;
}
