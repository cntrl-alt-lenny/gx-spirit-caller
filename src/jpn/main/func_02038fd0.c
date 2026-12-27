#include <nnsys/fnd.h>

typedef unsigned int u32;
typedef unsigned char u8;
struct Entry { int a,b,c,size,e; u32 key; int offset; u8 refs,state,type,mode; };
struct File { u8 pad[8]; int end; u8 padc[0x2c]; u32 count; int offsets[2]; };
extern int SND_GetWaveDataAddress(char *arr, int idx);
extern void *Sound_FindArchiveBlock(int a0);
extern void *func_02038c34(void *heap, int size, int alignment);
extern int func_02038e08(void *pos, u32 id, void *dst, int size, int off, int base);
extern void *data_0219b250;
extern char data_0219c3b4;
extern unsigned short data_0219c3a0;
struct Entry *func_02038fd0(struct File *file, u32 id, u32 index, u32 flags) {
    struct Entry *entry;
    u32 key;
    int ptr;
    int size;
    int mode;
    int direction;
    int offset;
    struct File *row;
    if (flags & 0x400) {
        direction = -1;
        mode = 2;
        if (flags & 0x200) mode = 1;

    } else {
        mode = 0;
        direction = 1;
    }
    key = id | (index << 6) | 0x8d00000;
    ptr = SND_GetWaveDataAddress((char *)file, index);
    if (ptr) {
        entry = (struct Entry *)(ptr - 0x20);
        entry->refs++;
    } else {
        entry = Sound_FindArchiveBlock(key);
        if (entry) {
            entry->refs++;
        } else {
            row = (struct File *)((u32 *)file + (file->count + index));
            offset = row->offsets[0];
            size = ((index < file->count - 1) ? row->offsets[1] : file->end) - offset;
            entry = func_02038c34(data_0219b250, size + 0x20, direction << 5);
            if (!entry) return 0;
            entry->key = key;
            entry->c = 0;
            entry->refs = 1;
            entry->offset = offset;
            entry->mode = mode;
            entry->type = 6;
            entry->size = size;
            entry->state = 2;
            if (flags & 0x8000) {
                if (size != func_02038e08(0, key, entry + 1, size, 0, offset)) return 0;
                entry->state = 1;
            }
            NNS_FndAppendListObject(&data_0219c3b4, (char *)entry);
        }
    }
    data_0219c3a0 = 0x81;
    return entry;
}
