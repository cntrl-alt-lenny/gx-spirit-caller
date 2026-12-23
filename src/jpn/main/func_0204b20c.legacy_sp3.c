#include "../game/match_record.h"

extern int func_02049118(int a);

int func_0204b20c(int target) {
    int i;

    if (func_0204987c()->unk2f4 == 0) {
        return 0;
    }

    for (i = 0; i < func_0204987c()->unk33c; i++) {
        int ret = func_02049118(*(unsigned char *)((char *)func_0204987c() + i + 0x2fc));
        if (ret > 0 && ret == target) {
            return 1;
        }
    }
    return 0;
}
