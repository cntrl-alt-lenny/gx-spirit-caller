#include "ov004_wifi.h"

extern void func_02098294(CardFile *file);
extern int func_02097f44(void *file, const char *name);
extern int func_02097efc(CardFile *file);
extern unsigned int func_020a2afc(CardFile *file);
extern int func_020a2690(CardFile *file, void *header, unsigned int size);
extern int func_020a2324(const GameInfo *in, u8 *file);

int func_ov004_021fb404(const GameInfo *in) {
    CardFile file;
    CardFile *p;
    int result = 0;

    if (in->programPath == 0) {
        p = 0;
    } else {
        func_02098294(&file);
        if (!func_02097f44(&file, in->programPath)) {
            return 0;
        }
        p = &file;
    }
    if (func_020a2afc(p)) {
        data_ov004_022939e8->segmentPtr = data_ov004_022939e8->segmentBuffer;
        if (data_ov004_022939e8->segmentPtr != 0 &&
            func_020a2690(p, data_ov004_022939e8->segmentPtr, 0x10000) &&
            func_020a2324(in, data_ov004_022939e8->segmentPtr)) {
            result = 1;
        }
    }
    if (p == &file) {
        func_02097efc(&file);
    }
    return result;
}
