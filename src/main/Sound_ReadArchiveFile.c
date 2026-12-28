#include <nnsys/snd_arc_info.h>

extern int File_ReadRomLocked(int *pos, int offset, void *buf, int count);
extern int gSoundArchiveRomOffset;
typedef struct Slot { unsigned short v; unsigned short w; } Slot;
extern Slot *gSoundWaveArcEntries;

typedef struct Ent { int a; unsigned b; int c; int d; } Ent;
typedef struct Tbl { int x; int y; unsigned cnt; Ent e[1]; } Tbl;
typedef struct Obj { char pad[0x84]; Tbl *tbl; } Obj;

int Sound_ReadArchiveFile(int *pos, unsigned id, char *dst, int size, int off, int base) {
    Tbl *t;
    Ent *e;
    unsigned rem;
    unsigned offset;
    unsigned src;
    int addr;
    int n = size;
    if (size < 0) size = -size;
    if (pos == 0) pos = &gSoundArchiveRomOffset;
    if (((id >> 20) & 0xf) == 0xd) {
        id = gSoundWaveArcEntries[id & 0x3f].v;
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
    File_ReadRomLocked(pos, src, dst + off, size);
    return size;
}
