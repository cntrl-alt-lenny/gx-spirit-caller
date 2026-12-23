#include <nitro/os_thread.h>

typedef struct {
    unsigned short f0, f2, f4;
    unsigned char f6, flags;
    int f8;
} Entry;

typedef struct Obj {
    struct Obj **owner;
    char pad04[0x64];
    int f68;
    char pad6c[8];
    void *f74;
    int f78, f7c, f80, f84;
    char pad88[0x24];
    unsigned short fac;
    unsigned char slots[2];
    unsigned short fb0;
    char padb2[6];
    unsigned short count;
    char padba[7];
    unsigned char fc1;
    char padc2[2];
} Obj;

extern Entry *data_0219b234;
extern int data_0219b248;
extern int data_0219b250;
extern OSMutex data_0219b28c;
extern OSMutex data_0219b2a4;
extern Obj data_0219d2a8[];

extern void func_020926d0(char *self);
extern void func_02092660(OSMutex *mutex);
extern int func_02038c34(int a, int b, int unused2);
extern void func_0209281c(int address, int size);
extern void func_0203bb5c(Obj *p);

int func_0203bbd8(Obj **owner, int index, int id, int arg) {
    Obj *o;
    Entry *entry = &data_0219b234[(unsigned short)id];
    int count;
    int buf;
    int size;

    data_0219b248 = 1;
    func_020926d0((char *)&data_0219b2a4);
    func_020926d0((char *)&data_0219b28c);
    o = &data_0219d2a8[index];
    o->f74 = 0;
    o->f78 = 0;
    o->f7c = 0;
    o->f80 = 0;
    o->f84 = 0;
    o->fc1 = 0;
    o->slots[0] = o->slots[1] = 0xff;
    o->fac = entry->f2;
    o->f68 = arg;
    count = 1;
    if (entry->flags & 0x40) count = 2;
    o->count = count;

    buf = func_02038c34(data_0219b250, 0xe0, -32);
    if (!buf) goto fail;
    o->f78 = buf;
    func_0209281c(buf, 0xe0);

    size = (count << 11) + 0x20;
    buf = func_02038c34(data_0219b250, size, -32);
    if (!buf) goto fail;
    o->f7c = buf;
    func_0209281c(buf, size);

    size = (count << 12) + 0x20;
    buf = func_02038c34(data_0219b250, size, -32);
    if (!buf) goto fail;
    o->f80 = buf;
    func_0209281c(buf, size);

    if (entry->flags & 0x20) {
        size = (count << 10) + 0x20;
        buf = func_02038c34(data_0219b250, size, -32);
        if (!buf) goto fail;
        o->f84 = buf;
        func_0209281c(buf, size);
    }

    o->owner = owner;
    *owner = o;
    o->fb0 = 0xa000;
    func_02092660(&data_0219b28c);
    func_02092660(&data_0219b2a4);
    data_0219b248 = 0;
    return 1;

fail:
    func_0203bb5c(o);
    func_02092660(&data_0219b28c);
    func_02092660(&data_0219b2a4);
    data_0219b248 = 0;
    return 0;
}
