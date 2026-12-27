#include "../game/match_record.h"
#include "runtime/intrinsics.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 magic[4];
    int kind;
    u8 command;
    u8 size;
    u16 tag;
    int arg1;
    int arg2;
} Header;
extern char data_020ff88c[];
/* Copy32's machine routine takes src, dst and byte count. */
extern void Copy32(const void *, void *, int);
extern char *func_02064f10(unsigned int addr, int port, char *buf);
/* The original caller consumes r0 although the current C definition says void. */
extern int GsBrowser_SendServerMessage(char *o, char *host, int port, void *x, int y);
int func_0204e944(int command, unsigned int addr, int port, const int *values, int count) {
    int buffer[37]; /* Header followed by up to 32 values */
    int i;
    int result;
    if (values != 0 && count != 0) {
        Copy32(values, &buffer[5], count * 4);
    } else {
        count = 0;
    }
    __memcpy(buffer, data_020ff88c, 5);
    ((Header *)buffer)->kind = 3;
    ((Header *)buffer)->command = command;
    ((Header *)buffer)->size = count * 4;
    ((Header *)buffer)->tag = DwcMatch_GetWork()->unk1a;
    ((Header *)buffer)->arg1 = DwcMatch_GetWork()->unk1c;
    ((Header *)buffer)->arg2 = DwcMatch_GetWork()->unk1f8;
    for (i = 0; i < 5; i++) {
        char *g = (char *)DwcMatch_GetWork();
        char *host = func_02064f10(addr, 0, 0);
        result = GsBrowser_SendServerMessage(*(char **)(g + 0xe4), host, port, buffer, ((Header *)buffer)->size + 0x14);
        if (result == 0) return result;
        if (result != 2) return result;
    }
    return result;
}
