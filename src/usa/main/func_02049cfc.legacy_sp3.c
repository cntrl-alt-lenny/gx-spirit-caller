#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u8 magic[4];
    u32 kind;
    u8 command;
    u8 size;
    u16 tag;
    u32 arg2;
    u32 arg1;
} Header;
extern int func_02046948(void);
extern void *DwcMatch_GetWork(void);
extern void func_02094688(const void *src, void *dst, u32 size);
extern int DwcMatch_HandleMatchCommand(int command, u32 arg1, u32 arg2, int tag, void *payload, int count);
extern u8 data_020ff88c[];
void func_02049cfc(u8 *src, u32 size) {
    Header header;
    u32 payload[32];
    u32 offset = 0;
    if (func_02046948() != 5) {
        if (func_02046948() != 6) return;
        if (((u8 *)DwcMatch_GetWork())[0x15] != 2 && ((u8 *)DwcMatch_GetWork())[0x15] != 3) return;
    }
    while (offset + 20 <= size) {
        func_02094688(src, &header, 20);
        if (strncmp(header.magic, data_020ff88c, 4) != 0) return;
        if (header.kind != 3) return;
        func_02094688(src + 20, payload, header.size);
        if (DwcMatch_HandleMatchCommand(header.command, header.arg1, header.arg2, header.tag, payload, header.size >> 2) == 0) return;
        offset += header.size + 20;
    }
}
