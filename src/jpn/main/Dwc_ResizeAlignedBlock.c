typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void *(*Fp3a)(int heap, int size, int align);
typedef void (*Fp3b)(int heap, void *p, int size);

extern Fp3a gDwcAllocFunc;
extern Fp3b gDwcFreeFunc;
extern void func_02094688(const void *src, void *dst, unsigned int size);

void *Dwc_ResizeAlignedBlock(int heap, void *p, int size, int d, int align) {
    void *r;
    r = gDwcAllocFunc(heap, d, align);
    if (r == 0) {
        return 0;
    }
    if (p != 0) {
        func_02094688(p, r, d);
        gDwcFreeFunc(heap, p, size);
    }
    return r;
}
