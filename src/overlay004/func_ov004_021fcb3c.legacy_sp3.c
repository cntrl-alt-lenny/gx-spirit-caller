typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 result;
} Args;

typedef struct {
    char pad0[0x13ac];
    int (*callback)(void *);
} Work;

extern Work *data_ov004_02293c68;

extern int func_ov004_021fca10(void);
extern int func_ov004_021fcacc(void);
extern void func_ov004_021fcc10(int result);
extern void func_ov004_021fcc30(int state);

void func_ov004_021fcb3c(Args *args) {
    if (args->result != 0) {
        func_ov004_021fcc10(args->result);
        func_ov004_021fcc30(9);
        return;
    }
    if (data_ov004_02293c68->callback != 0) {
        if (func_ov004_021fcacc() == 0) {
            func_ov004_021fcc30(9);
        }
        return;
    }
    if (func_ov004_021fca10() == 0) {
        func_ov004_021fcc30(9);
    }
}
