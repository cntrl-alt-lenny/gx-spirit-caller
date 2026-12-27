#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

typedef unsigned char u8;
typedef struct { unsigned id:24; unsigned flags:8; } Ref;
typedef struct { unsigned short state; char pad[2]; unsigned short mode; short index; } Ctl;
typedef struct Rec { char pad[8]; int f8; int size; char pad10[4]; int id; int f18; u8 refs, status, type, kind; char data[1]; } Rec;
typedef struct { char pad[0x10]; Rec *rec; char pad14[0x42]; u8 f56, f57; } Out;
typedef struct { short a, b; } Entry;
typedef struct thing_s { char pad[0x14]; unsigned field14; } thing_t;
typedef struct node_0207d430 node_0207d430_t;
typedef struct { char pad[0x24]; node_0207d430_t *head; } owner_0207d430_t;
extern Ctl data_0219c3a0;
extern Entry *data_0219b21c;
extern owner_0207d430_t *data_0219b250;
extern char data_0219c3b4[];
extern unsigned short *data_0219b23c;
extern void *func_02038c34(void *heap, int size, int alignment);
extern int func_02038e08(int *pos, int id, void *dst, int size, int off, int base);
extern void func_02038f60(thing_t *t);
extern int func_02039940(int *a, Ref *b);
extern void *Sound_FindArchiveBlock(int a0);
extern void func_0203a848(int a0);
typedef owner_0207d430_t Owner;
extern unsigned func_0207d2c4(Owner *p, int alignment);
extern int NNS_FndGetTotalFreeSizeForExpHeap(owner_0207d430_t *p);

Rec *func_02039130(Out *out, int a, int b, int flags) {
    Rec *rec;
    unsigned short count;
    int *ap;
    Ref *bp;
    int fileid;
    int size;
    int dir;
    int size2;
    Rec *other;
    int key;
    int needed;
    int kind;
    int id;
    if (data_0219c3a0.mode) {
        ap = NNS_SndArcGetBankInfo(a);
        if (!ap) return 0;
        bp = NNS_SndArcGetWaveArcInfo(b);
        if (!bp) return 0;
        func_02039940(ap, bp);
        return (Rec *)NNS_SndArcGetFileAddress(bp->id);
    }
    if (flags & 0x400) {
        dir = -1;
        kind = 2;
        if (flags & 0x200) kind = 1;
    } else { kind = 0; dir = 1; }
    ap = NNS_SndArcGetBankInfo(a);
    if (!ap) return 0;
    key = *ap;
    bp = NNS_SndArcGetWaveArcInfo(b);
    if (!bp) return 0;
    fileid = bp->id;
    count = (unsigned short)data_0219b21c[b].b;
    rec = Sound_FindArchiveBlock(fileid);
    if (rec) rec->refs++;
    else {
        size = count * 4 + 0x3c;
        size2 = size + count * 4 + 4;
        rec = func_02038c34(data_0219b250, size2 + 0x20, dir << 5);
        if (!rec) return 0;
        DC_FlushRange(rec, size2 + 0x40);
        rec->id = fileid;
        rec->f8 = 0;
        rec->refs = 1;
        rec->f18 = 0;
        rec->kind = kind;
        rec->type = 7;
        rec->size = size;
        rec->status = 2;
        *(int *)((char *)rec + size2 + 0x1c) = 0;
        if (flags & 0x8000) {
            if (func_02038e08(0, fileid, rec->data, size, 0, 0) != size) return 0;
            rec->status = 1;
            NNS_SndArcSetFileAddress(fileid, (int)rec->data);
        }
        NNS_FndAppendListObject(data_0219c3b4, (char *)rec);
    }
    id = data_0219c3a0.index | 0x86f0000;
    other = Sound_FindArchiveBlock(id);
    if (other) other->refs++;
    else {
        size = count * 4 + 0x34;
        needed = size + data_0219b23c[a] * 32 + 0x20;
        other = 0;
        if (flags & 0x1000) {
            if (func_0207d2c4(data_0219b250, 0x20) >= (unsigned)needed)
                other = func_02038c34(data_0219b250, size, dir << 5);
        } else {
            if ((unsigned)NNS_FndGetTotalFreeSizeForExpHeap(data_0219b250) >= (unsigned)needed)
                other = func_02038c34(data_0219b250, size, dir << 5);
        }
        if (!other) {
            rec->refs--;
            if (!rec->refs) func_0203a848((int)rec);
            return 0;
        }
        DC_FlushRange(other, size);
        other->id = id;
        other->f8 = 0;
        other->refs = 1;
        other->f18 = 0;
        other->kind = kind;
        other->type = 4;
        other->size = size;
        other->status = 1;
        Fill32(0, other->data, size - 0x20);
        *(short *)((char *)other + 0x30) = count;
        *(short *)((char *)other + 0x28) = a;
        *(short *)((char *)other + 0x2c) = b;
        *(short *)((char *)other + 0x2a) = key;
        *(short *)((char *)other + 0x2e) = fileid;
        *(int *)((char *)other + 0x24) = data_0219b23c[a] << 5;
        *(int *)((char *)other + 0x20) = 0;
        NNS_FndAppendListObject(data_0219c3b4, (char *)other);
        out->f57 = 0;
        out->f56 = 8;
    }
    out->rec = other;
    data_0219c3a0.state = 0x81;
    func_02038f60((thing_t *)rec);
    return rec;
}
