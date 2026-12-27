#include <nitro/fs.h>
#include <nitro/mi.h>

typedef struct {
    unsigned offset;
    int length;
} Table;

typedef struct {
    char pad[0x1c];
    unsigned flags;
    char pad20[12];
    Table tables[2];
    unsigned f3c, f40;
    void *f44, *f48, *f4c;
    int (*f50)(int, int, int, int);
} Device;

typedef struct {
    int field_0, field_4, field_8, field_c, field_10;
    char _pad_14[4];
    int field_18, field_1c;
} Obj_t;

extern int FS_OpenFileDirect(int *file, int archive, int start, int end, int a4);
extern int FSi_ReadMemoryCore(int a0, int a1, int a2, int a3);

static inline void readPart(int *buf, Device *o, Table *table, char *dst) {
    if (FS_OpenFileDirect(buf, (int)o, table->offset, table->offset + table->length, -1)) {
        if (FS_ReadFile(buf, dst, table->length) < 0) {
            MI_CpuFill8(dst, 0, table->length);
        }
        FS_CloseFile(buf);
    }
}

unsigned FS_LoadArchiveTables(Device *o, void *p, unsigned limit) {
    unsigned required;
    int size = o->tables[0].length + o->tables[1].length + 0x20;

    if ((required = ((unsigned)size + 0x1f) & ~0x1f) <= limit) {
        union {
            Obj_t header;
            int words[18];
        } file;
        char *q = (char *)(((unsigned)p + 0x1f) & ~0x1f);

        FS_InitFile(&file.header);
        readPart(file.words, o, &o->tables[0], q);
        o->tables[0].offset = (unsigned)q;
        q += o->tables[0].length;
        readPart(file.words, o, &o->tables[1], q);
        o->tables[1].offset = (unsigned)q;
        o->f44 = p;
        o->f50 = FSi_ReadMemoryCore;
        o->flags |= 4;
    }
    return required;
}
