extern char *GetSystemWork(void);
extern int func_020195b8(void);
extern int func_02019630(void);
extern int func_0201b7a0(void *o);
extern void func_0201ab70(int v);
extern void func_0201b774(void);

struct Bit0 { unsigned int b : 1; };

void func_02017ac8(void *o) {
    char *w = GetSystemWork();

    if (((struct Bit0 *)(w + 0x8d8))->b == 0) {
        return;
    }
    if (*(int *)(w + 0x920) != 1) {
        return;
    }

    switch (*(int *)(w + 0x924)) {
    case 1:
        *(int *)(w + 0x924) = 4;
        /* fallthrough */
    case 4:
        if (func_0201b7a0(o) != 5) {
            return;
        }
        if (func_02019630() != 0x68) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00250100;
        *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
        return;
    case 3:
        if (((struct Bit0 *)(w + 0x8e0))->b != 0) {
            return;
        }
        if (func_020195b8() != 0) {
            goto L_b;
        }
        *(int *)((char *)o + 8) = 0x00250101;
        return;
L_b:
        *(int *)((char *)o + 8) = 0x00250102;
        return;
    case 2:
        *(int *)((char *)o + 8) = 0x00250103;
        func_0201b774();
        func_0201ab70(7);
        return;
    }
}
