/* func_0206aac8 -> route as func_0206aac8.legacy_sp3.c (mwcc 1.2/sp4).
 * Counted loop: for i in [0, p->f480), release p->arr[i] (the int array at
 * offset 0x84) via func_0206b408(p, p->arr[i]); then clear p->f480.
 * VERIFIED byte-exact under sp3: arr[255] sizing places f480 at 0x480 and
 * yields add r0,r5,r4,lsl#2; ldr [r0,#0x84]. */
extern void func_0206b408(void *self, int v);

struct S {
    int  f0;
    char pad[0x80];
    int  arr[255];   /* 0x84 .. 0x47f */
    int  f480;       /* 0x480 */
};

void func_0206aac8(struct S *p) {
    int i;
    for (i = 0; i < p->f480; i++) {
        func_0206b408(p, p->arr[i]);
    }
    p->f480 = 0;
}
