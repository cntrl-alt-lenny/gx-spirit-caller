#include <nitro/fs.h>
#include <nitro/fs_inner.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Obj Obj;
typedef struct Obj_t Obj_t;
typedef struct { char *buffer; u32 capacity; u16 size, index; } Output;
typedef struct { u32 pad[2]; u32 *data; u32 flags; u32 pad10[4]; u32 id; u16 index; char pad26[10]; Output out; } Input;
typedef struct { u32 pad0; union { u32 id; u16 index; } key; u32 pad8; int isdir; u32 length; char name[128]; } Entry;
struct Obj { u32 pad0[2]; u32 *data; u32 flags; u32 pad10[4]; u32 pad20; u16 parent, pad26; u32 pad28; u32 nextParent; Entry *entry; u32 mode; u32 pad38[5]; };
extern void FSi_SeekDirDirect(void *context, int index);
extern void func_02094688(const void *src, void *dst, u32 size);
extern char gFsDriveSeparator[];
static inline int special(Input *p) { if (p->flags & 0x20) return 1; else return 0; }
int Fs_BuildPath(void *file) {
    Input *input = file;
    Entry entry;
    Obj ctx;
    u32 *data;
    Output *out;
    u32 index;
    u32 id;
    char *buffer;
    u32 size;
    u32 parent, n, pos, len;
    data = input->data;
    out = &input->out;
    FS_InitFile((Obj_t *)&ctx);
    ctx.data = input->data;
    if (special(input) != 0U) { id = 0x10000; index = input->index; }
    else {
        id = input->id;
        if (out->size) index = out->index;
        else {
            u32 i = 0, count = 0; index = 0x10000;
            do {
                FSi_SeekDirDirect(&ctx, i);
                if (i == 0) count = ctx.nextParent;
                ctx.entry = &entry; ctx.mode = 1;
                if (FSi_TranslateCommand(&ctx, 3) == 0) {
                    do {
                        if (entry.isdir == 0 && entry.key.id == id) { index = ctx.parent; break; }
                    } while (FSi_TranslateCommand(&ctx, 3) == 0);
                }
                if (index != 0x10000) break;
                i++;
            } while (i < count);
        }
    }
    if (index == 0x10000) { out->size = 0; return 1; }
    if (out->size == 0) {
        n = 0; if (*data <= 0xff) n += 1; else if (*data <= 0xff00) n += 2; else n += 3;
        n += 2;
        if (id != 0x10000) n += entry.length;
        parent = index;
        if (index != 0) {
            FSi_SeekDirDirect(&ctx, index);
            do {
                FSi_SeekDirDirect(&ctx, ctx.nextParent);
                ctx.entry = &entry; ctx.mode = 1;
                if (FSi_TranslateCommand(&ctx, 3) == 0) {
                    do {
                        if (entry.isdir != 0 && entry.key.index == parent) { n += entry.length + 1; break; }
                    } while (FSi_TranslateCommand(&ctx, 3) == 0);
                }
                parent = ctx.parent;
            } while (parent != 0);
        }
        out->size = n + 1; out->index = index;
    }
    buffer = out->buffer;
    if (buffer == 0) return 0;
    size = out->size;
    if (out->capacity < size) return 1;
    pos = 0;
    if (*data <= 0xff) len = 1; else if (*data <= 0xff00) len = 2; else len = 3;
    func_02094688(data, buffer, len);
    pos += len;
    func_02094688(gFsDriveSeparator, buffer + pos, 2);
    FSi_SeekDirDirect(&ctx, index);
    if (id != 0x10000) {
        ctx.entry = &entry; ctx.mode = 0;
        if (FSi_TranslateCommand(&ctx, 3) == 0) {
            do { if (entry.isdir == 0 && entry.key.id == id) break; } while (FSi_TranslateCommand(&ctx, 3) == 0);
        }
        len = entry.length + 1;
        func_02094688(entry.name, buffer + size - len, len);
        size -= len;
    } else { *(buffer + size - 1) = 0; size--; }
    if (index != 0) {
        do {
            FSi_SeekDirDirect(&ctx, ctx.nextParent);
            ctx.entry = &entry; ctx.mode = 0;
            *(buffer + size - 1) = '/'; size--;
            if (FSi_TranslateCommand(&ctx, 3) == 0) {
                do {
                    if (entry.isdir != 0 && entry.key.index == index) {
                        len = entry.length;
                        func_02094688(entry.name, buffer + size - len, len);
                        size -= len; break;
                    }
                } while (FSi_TranslateCommand(&ctx, 3) == 0);
            }
            index = ctx.parent;
        } while (index != 0);
    }
    return 0;
}
