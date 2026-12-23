#include "ov004_wifi.h"

typedef struct {
    char unk_0[0x48];
} File;

extern void func_02098388(File *file);
extern int func_02098038(void *file, const char *name);
extern int func_02097ff0(File *file);
extern unsigned int func_020a2bf0(File *file);
extern int func_020a2784(File *file, void *header, unsigned int size);
extern int func_020a2418(const GameInfo *in, u8 *file);

int func_ov004_021fb664(const GameInfo *in) {
    File file;
    File *p;
    int result = 0;

    if (in->programPath == 0) {
        p = 0;
    } else {
        func_02098388(&file);
        if (!func_02098038(&file, in->programPath)) {
            return 0;
        }
        p = &file;
    }
    if (func_020a2bf0(p)) {
        data_ov004_02293c48->segmentPtr = data_ov004_02293c48->segmentBuffer;
        if (data_ov004_02293c48->segmentPtr != 0 &&
            func_020a2784(p, data_ov004_02293c48->segmentPtr, 0x10000) &&
            func_020a2418(in, data_ov004_02293c48->segmentPtr)) {
            result = 1;
        }
    }
    if (p == &file) {
        func_02097ff0(&file);
    }
    return result;
}
