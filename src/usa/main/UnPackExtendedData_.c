#include "game/cell_attributes.h"

extern void NNSi_G2dUnpackUserExCellAttrBank(struct G2dCellAttributes *p);

void UnPackExtendedData_(void *p) {
    NNSi_G2dUnpackUserExCellAttrBank((struct G2dCellAttributes *)((char *)p + 8));
}
