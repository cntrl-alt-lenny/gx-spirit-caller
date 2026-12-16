typedef unsigned char u8;
typedef struct { unsigned id:24; unsigned flags:8; } Ref;
typedef struct { unsigned short state; char pad[2]; unsigned short mode; short index; } Ctl;
typedef struct Rec { char pad[8]; int f8; int size; char pad10[4]; int id; int f18; u8 refs, status, type, kind; char data[1]; } Rec;
typedef struct { char pad[0x10]; Rec *rec; char pad14[0x42]; u8 f56, f57; } Out;
typedef struct { short a, b; } Entry;
typedef struct thing_s { char pad[0x14]; unsigned field14; } thing_t;
typedef struct node_0207d430 node_0207d430_t;
typedef struct { char pad[0x24]; node_0207d430_t *head; } owner_0207d430_t;
extern Ctl data_0219c480;
extern Entry *data_0219b2fc;
extern owner_0207d430_t *data_0219b330;
extern char data_0219c494[];
extern unsigned short *data_0219b31c;
extern int func_02038c84(int a, int b, int unused2);
extern int func_02038e58(int, int, void *, int, int, int);
extern void func_02038fb0(thing_t *t);
extern int func_02039990(int *a, Ref *b);
extern void *func_0203a84c(int a0);
extern void func_0203a898(int a0);
extern void func_0207d12c(char *r0, char *r1);
typedef owner_0207d430_t Owner;
extern unsigned func_0207d3ac(Owner *p, int alignment);
extern int func_0207d430(owner_0207d430_t *p);
extern void func_02089008(int idx, int arg);
extern unsigned int func_02089024(unsigned int idx);
extern void *func_02089260(int idx);
extern void *func_020892c4(int idx);
extern void func_02092904(void *, int);
extern void Fill32(int, void *, int);

Rec *func_02039180(Out *out, int a, int b, int flags) {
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
    if (data_0219c480.mode) {
        ap = func_020892c4(a);
        if (!ap) return 0;
        bp = func_02089260(b);
        if (!bp) return 0;
        func_02039990(ap, bp);
        return (Rec *)func_02089024(bp->id);
    }
    if (flags & 0x400) {
        dir = -1;
        kind = 2;
        if (flags & 0x200) kind = 1;
    } else { kind = 0; dir = 1; }
    ap = func_020892c4(a);
    if (!ap) return 0;
    key = *ap;
    bp = func_02089260(b);
    if (!bp) return 0;
    fileid = bp->id;
    count = (unsigned short)data_0219b2fc[b].b;
    rec = func_0203a84c(fileid);
    if (rec) rec->refs++;
    else {
        size = count * 4 + 0x3c;
        size2 = size + count * 4 + 4;
        rec = (Rec *)func_02038c84((int)data_0219b330, size2 + 0x20, dir << 5);
        if (!rec) return 0;
        func_02092904(rec, size2 + 0x40);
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
            if (func_02038e58(0, fileid, rec->data, size, 0, 0) != size) return 0;
            rec->status = 1;
            func_02089008(fileid, (int)rec->data);
        }
        func_0207d12c(data_0219c494, (char *)rec);
    }
    id = data_0219c480.index | 0x86f0000;
    other = func_0203a84c(id);
    if (other) other->refs++;
    else {
        size = count * 4 + 0x34;
        needed = size + data_0219b31c[a] * 32 + 0x20;
        other = 0;
        if (flags & 0x1000) {
            if (func_0207d3ac(data_0219b330, 0x20) >= (unsigned)needed)
                other = (Rec *)func_02038c84((int)data_0219b330, size, dir << 5);
        } else {
            if ((unsigned)func_0207d430(data_0219b330) >= (unsigned)needed)
                other = (Rec *)func_02038c84((int)data_0219b330, size, dir << 5);
        }
        if (!other) {
            rec->refs--;
            if (!rec->refs) func_0203a898((int)rec);
            return 0;
        }
        func_02092904(other, size);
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
        *(int *)((char *)other + 0x24) = data_0219b31c[a] << 5;
        *(int *)((char *)other + 0x20) = 0;
        func_0207d12c(data_0219c494, (char *)other);
        out->f57 = 0;
        out->f56 = 8;
    }
    out->rec = other;
    data_0219c480.state = 0x81;
    func_02038fb0((thing_t *)rec);
    return rec;
}
