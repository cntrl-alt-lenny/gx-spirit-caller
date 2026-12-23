#include "ov004_wifi.h"
#include <nitro/fs.h>

extern unsigned int func_020a2bf0(CardFile *file);
extern int func_020a2784(CardFile *file, void *header, unsigned int size);
extern int func_020a2418(const GameInfo *in, u8 *file);

int func_ov004_021fb664(const GameInfo *in) {
    CardFile file;
    CardFile *p;
    int result = 0;

    if (in->programPath == 0) {
        p = 0;
    } else {
        FS_InitFile(&file);
        if (!FS_OpenFile(&file, in->programPath)) {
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
        FS_CloseFile(&file);
    }
    return result;
}
