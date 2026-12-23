#include "../game/match_record.h"

extern void func_0204f958(void);
typedef struct {
    unsigned char pad[0x24];
    int a[32];
    unsigned short b[40];
    int c[69];
    int d[32];
    unsigned short e[32];
    unsigned char f[32];
    unsigned int mask;
} State;
int func_0204fa08(int index, int count) {
    int result;
    int i;
    if (!func_0204987c()) return 0;
    result = func_0204987c()->unkf4[index];
    ((State *)func_0204987c())->mask &= ~(1 << func_0204987c()->unk2c8[index]);
    func_0204f958();
    if (index < count - 1) {
        for (i = 0; i < count - index - 1; i++) {
            func_0204987c()->unk24[index + i] = func_0204987c()->unk24[index + i + 1];
            func_0204987c()->unka4[index + i] = func_0204987c()->unka4[index + i + 1];
            func_0204987c()->unkf4[index + i] = func_0204987c()->unkf4[index + i + 1];
            func_0204987c()->unk208[index + i] = func_0204987c()->unk208[index + i + 1];
            func_0204987c()->unk288[index + i] = func_0204987c()->unk288[index + i + 1];
            func_0204987c()->unk2c8[index + i] = func_0204987c()->unk2c8[index + i + 1];
        }
    }
    if (count > 0) {
        func_0204987c()->unk24[count-1] = 0;
        func_0204987c()->unka4[count-1] = 0;
        func_0204987c()->unkf4[count-1] = 0;
        func_0204987c()->unk208[count-1] = 0;
        func_0204987c()->unk288[count-1] = 0;
        func_0204987c()->unk2c8[count-1] = 0;
    }
    return result;
}
