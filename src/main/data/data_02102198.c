/* data_02102198: how NNS_G2dApplyOamManagerToHW copies sprites to the memory of each screen. */
#include <nitro/mi.h>

typedef void CopySprites(const void *src, unsigned int offset, unsigned int size);

extern CopySprites func_0207f4e8;
extern CopySprites func_0207f4f8;

CopySprites *data_02102198[5] = {
    func_0207f4e8,
    func_0207f4f8,
};
