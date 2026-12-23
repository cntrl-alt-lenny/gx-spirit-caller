#include <nnsys/snd_arc_info.h>

extern int func_01ff8000(int *pos, int offset, void *buf, int count);
extern int data_0219c3a8;
typedef struct Slot { unsigned short v; unsigned short w; } Slot;
extern Slot *data_0219b21c;

typedef struct Ent { int a; unsigned b; int c; int d; } Ent;
typedef struct Tbl { int x; int y; unsigned cnt; Ent e[1]; } Tbl;
typedef struct Obj { char pad[0x84]; Tbl *tbl; } Obj;

int func_02038e08(int *pos, unsigned id, char *dst, int size, int off, int base) {
    Tbl *t;
    Ent *e;
    unsigned rem;
    unsigned offset;
    unsigned src;
    int addr;
    int n = size;
    if (size < 0) size = -size;
    if (pos == 0) pos = &data_0219c3a8;
    if (((id >> 20) & 0xf) == 0xd) {
        id = data_0219b21c[id & 0x3f].v;
    }
    t = ((Obj *)NNS_SndArcGetCurrent())->tbl;
    if (id >= t->cnt) return -1;
    e = &t->e[id];
    rem = e->b - off;
    offset = (unsigned)off;
    if ((unsigned)size > rem) size = rem;
    src = offset + (e->a + base);
    addr = (src + *pos) & 0x1ff;
    if (n < 0 && size == 0x200 && addr != 0 && (addr & 3) == 0) size = 0x200 - addr;
    func_01ff8000(pos, src, dst + off, size);
    return size;
}
