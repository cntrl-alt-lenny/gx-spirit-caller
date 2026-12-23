typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void *(*Fp3a)(int heap, int size, int align);
typedef void (*Fp3b)(int heap, void *p, int size);

extern Fp3a data_0219d9ec;
extern Fp3b data_0219d9e8;
extern void func_02094688(const void *src, void *dst, unsigned int size);

void *func_020453ac(int heap, void *p, int size, int d, int align) {
    void *r;
    r = data_0219d9ec(heap, d, align);
    if (r == 0) {
        return 0;
    }
    if (p != 0) {
        func_02094688(p, r, d);
        data_0219d9e8(heap, p, size);
    }
    return r;
}
