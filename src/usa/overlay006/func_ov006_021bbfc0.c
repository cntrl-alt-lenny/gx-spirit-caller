/* Sets up the numbered cells of the selected page (rows x cols), one extra cell on page 4, and
 * clears the cells after the last one used. */
#include <nitro/types.h>

typedef struct { int key, val, pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
struct Entry {
    int x, y, start, count, pages, e, f;
    unsigned char status[4];
    unsigned mode:1, more:1, rest:30;
};
struct Object {
    Obj *obj;
    char pad04[0x3c]; int mode;
    char pad44[0xc]; int selected;
    char pad54[0xc]; int extra;
    char pad64[0xc]; int mask;
    char pad74[0xc]; int disabled;
    char pad84[0x1c];
    struct Entry slots[5];
    char pad154[0x20];
    s8 text[40][32];
};
extern int func_0202160c(Obj *o, int key, int idx);
extern void func_0202165c(void *p, int index, int value);
extern int func_0202bacc(int a);
extern unsigned short func_ov006_021b6c1c(char *p, int sel, int idx, int flag);
extern int func_ov006_021b6e50(char *base, int kind, unsigned short val);
extern int func_ov006_021be4ac(struct Object *obj);
extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern char data_ov006_0224f328[];
extern const s8 data_ov006_021cdbf4[];

int func_ov006_021bbfc0(struct Object *s) {
    int flags;
    struct Entry *slot = &s->slots[s->selected];
    int item, j;
    void *handle;
    int wrapped, cols, index;
    unsigned short value;
    int i, x, y, rows, available, display;

    func_ov006_021be4ac(s);
    func_0202165c((void *)func_0202160c(s->obj, 5, 2), 0, 1);
    cols = slot->mode ? 10 : 1;
    rows = s->selected == 4 ? 3 : 4;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            index = i * cols + j;
            item = cols * (slot->start + i) + j;
            wrapped = cols * ((slot->start + i) % rows) + j;
            value = func_ov006_021b6c1c(data_ov006_0224f328, s->selected, item, slot->mode);
            available = func_ov006_021b6e50(data_ov006_0224f328, s->selected, value);
            flags = 0;
            if (item < slot->count) {
                flags |= 1;
                if (s->disabled == 0) {
                    flags |= 0xc0;
                    if (s->mask == 0 || (s->mask & (1 << i))) flags |= 0x200;
                }
            }
            if (available == 0) flags |= 4;
            handle = (void *)func_0202160c(s->obj, 5, wrapped + 3);
            if (s->selected == 4) {
                x = j * 23 + 14;
                y = i * 32 + 0x56;
            } else {
                x = j * 23 + 14;
                y = i * 32 + 0x36;
            }
            func_0202165c(handle, 2, index + 1);
            func_0202165c(handle, 3, x);
            func_0202165c(handle, 4, y);
            func_0202165c(handle, 17, 3);
            func_0202165c(handle, 18, 1);
            func_0202165c(handle, 0, flags);
            if (s->mode == 6 && func_0202bacc(value) == 0) display = 0;
            else display = func_ov006_021b6c1c(data_ov006_0224f328, s->selected, item, slot->mode);
            OS_SPrintf(s->text[i * cols + j], data_ov006_021cdbf4, display);
        }
    }
    if (s->selected == 4) {
        index = cols * rows;
        display = s->extra;
        handle = (void *)func_0202160c(s->obj, 5, index + 3);
        func_0202165c(handle, 2, index + 1);
        func_0202165c(handle, 3, 14);
        func_0202165c(handle, 4, 0x36);
        func_0202165c(handle, 17, 3);
        func_0202165c(handle, 18, 1);
        func_0202165c(handle, 0, 0x2c1);
        OS_SPrintf(s->text[index], data_ov006_021cdbf4, display);
    }
    for (i = index + 1; i < 40; i++) {
        func_0202165c((void *)func_0202160c(s->obj, 5, i + 3), 0, 0);
    }
    s->mask = 0;
    s->disabled = 0;
    return 1;
}
