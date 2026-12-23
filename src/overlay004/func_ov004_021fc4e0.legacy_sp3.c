#include "ov004_wifi.h"

struct Arg {
    unsigned short unk0;
    unsigned short unk2;
};

void func_ov004_021fc4e0(struct Arg *arg) {
    if (arg->unk2 != 0) {
        func_ov004_021fcc10(arg->unk2);
        return;
    }
    func_ov004_021fcc30(1);
}
