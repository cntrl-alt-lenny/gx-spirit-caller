#include <nitro/mi.h>
#include <runtime/string.h>

typedef struct { unsigned char zero; unsigned char type; unsigned short port; int address; } Header;
/* The Fill32 assembly entry takes value, destination and size in r0-r2. */
extern void *DwcMatch_GetWork(void);
extern void GsReport_HandleQueryPacket(void *object, unsigned char *text, int length, Header *from);
extern void GsNat_DispatchPacket(unsigned char *p, int len, int arg);
extern unsigned char data_02101598[];
int func_020506b0(int unused, int address, int port, unsigned char *text, int length) {
    Header header;
    unsigned char first;
    if (length == 0 || text == 0) return 0;
    Fill32(0, &header, 8);
    header.type = 2;
    header.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    header.address = address;
    first = text[0];
    if ((first == 0xfe && text[1] == 0xfd) || first == 0x5c) {
        if (*(void **)((char *)DwcMatch_GetWork() + 0x10)) {
            GsReport_HandleQueryPacket(*(void **)((char *)DwcMatch_GetWork() + 0x10), text, length, &header);
        }
    } else if (memcmp(text, data_02101598, 6) == 0) {
        GsNat_DispatchPacket(text, length, (int)&header);
    } else {
        int result;
        if (first != 0xfe) {
            result = 0;
        } else {
            return 0;
        }
        return result;
    }
    return 1;
}
