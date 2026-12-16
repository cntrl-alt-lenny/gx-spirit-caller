typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u32 digest[5]; } Entry;
static inline const Entry *hashTable(void) {
    extern Entry data_02102c44[];
    return data_02102c44;
}
extern u32 func_02098cdc(u8 *p);
extern int func_020989a8(unsigned int expected, int a1, int a2);
extern void func_020945f4(void *dst, int val, int size);
extern void func_02093bfc(void);
extern void func_02000950(void *p);
extern void func_02092904(void *p, int size);

typedef void (*Init)(void);
typedef struct {
    u32 id;
    u8 *start;
    u32 size;
    u32 extra;
    Init *first;
    Init *last;
    u32 file;
    u32 packedSize : 24;
    u32 flags : 8;
} Overlay;

void func_020988a8(Overlay *p) {
    Init *cur;
    Init *end;
    u32 size = func_02098cdc((u8 *)p);

    if (*(unsigned short *)0x027ffc40 == 2) {
        int ok = 0;
        if (p->flags & 2) {
            extern Entry data_02102c44[];
            int span = (int)data_02102c44 - (int)hashTable();
            if (p->id < span / (int)sizeof(Entry)) {
                ok = func_020989a8((u32)hashTable()[p->id].digest, (int)p->start, size);
            }
        }
        if (!ok) {
            func_020945f4(p->start, 0, size);
            func_02093bfc();
            return;
        }
    }
    if (p->flags & 1) {
        func_02000950(p->start + size);
    }
    func_02092904(p->start, p->size);
    cur = p->first;
    end = p->last;
    for (; cur < end; cur++) {
        if (*cur) (*cur)();
    }
}
