/* func_ov014_021b264c: if self->f2c==0, run one of two setup calls
 * (func_020aad04 vs func_02094410) depending on whether a bitfield
 * match holds between data_02104e6c's field_4 and its byte at 0xa3c;
 * either way, fall into the shared reset tail that clears self's first
 * 4 fields, then either arms self via func_ov005_021acf10 or defers to
 * func_ov014_021b2eb8. Always returns 1.
 */

extern void func_02094410(int a, void *b, int c);
extern void func_020aad04(void *a, void *b);
extern int func_ov005_021acf10(void *a, int b);
extern void func_ov014_021b2eb8(void *self);

typedef struct {
    char _pad4[4];
    unsigned int mode : 3;
    char _pad_rest[0xa3c - 4 - 4];
    unsigned char mode2 : 3;
} D104f4c;
extern D104f4c data_02104e6c;
extern char data_021058a9[];
extern char data_ov014_02234f94[];
extern char data_ov014_021b4f40[];

int func_ov014_021b264c(char *self) {
    if (*(int *)(self + 0x2c) == 0) {
        func_02094410(0, data_ov014_02234f94, 0x4c);
        if (data_02104e6c.mode == data_02104e6c.mode2) {
            func_020aad04(self + 0xc, data_021058a9);
        } else {
            func_02094410(0, self + 0xc, 0x20);
        }
    }

    *(int *)(self + 0x2c) = 0;
    *(int *)(self + 0x8) = 0;
    *(int *)self = 0;
    *(int *)(self + 0x4) = 0;

    if (*(int *)(data_ov014_021b4f40 + 0x44) != 0) {
        *(int *)(self + 0x2c) = 1;
        func_ov005_021acf10(self + 0xc, 3);
    } else {
        func_ov014_021b2eb8(self);
    }
    return 1;
}
