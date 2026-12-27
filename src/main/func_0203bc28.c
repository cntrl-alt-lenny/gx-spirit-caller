#include <nitro/os_thread.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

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
    void *f78, *f7c, *f80, *f84;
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

extern Entry *data_0219b314;
extern int data_0219b328;
extern void *data_0219b330;
extern OSMutex data_0219b36c;
extern OSMutex data_0219b384;
extern Obj data_0219d388[];

extern void *func_02038c84(void *heap, int size, int alignment);
extern void func_0203bbac(Obj *p);

int func_0203bc28(Obj **owner, int index, int id, int arg) {
    Obj *o;
    Entry *entry = &data_0219b314[(unsigned short)id];
    int count;
    void *buf;
    int size;

    data_0219b328 = 1;
    OS_LockMutex((char *)&data_0219b384);
    OS_LockMutex((char *)&data_0219b36c);
    o = &data_0219d388[index];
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

    buf = func_02038c84(data_0219b330, 0xe0, -32);
    if (!buf) goto fail;
    o->f78 = buf;
    DC_FlushRange(buf, 0xe0);

    size = (count << 11) + 0x20;
    buf = func_02038c84(data_0219b330, size, -32);
    if (!buf) goto fail;
    o->f7c = buf;
    DC_FlushRange(buf, size);

    size = (count << 12) + 0x20;
    buf = func_02038c84(data_0219b330, size, -32);
    if (!buf) goto fail;
    o->f80 = buf;
    DC_FlushRange(buf, size);

    if (entry->flags & 0x20) {
        size = (count << 10) + 0x20;
        buf = func_02038c84(data_0219b330, size, -32);
        if (!buf) goto fail;
        o->f84 = buf;
        DC_FlushRange(buf, size);
    }

    o->owner = owner;
    *owner = o;
    o->fb0 = 0xa000;
    OS_UnlockMutex(&data_0219b36c);
    OS_UnlockMutex(&data_0219b384);
    data_0219b328 = 0;
    return 1;

fail:
    func_0203bbac(o);
    OS_UnlockMutex(&data_0219b36c);
    OS_UnlockMutex(&data_0219b384);
    data_0219b328 = 0;
    return 0;
}
