#include "../../game/display_tables.h"

/* The projection command updates entries 0, 5, 12 and 13 from the texture dimensions. */
Matrix44 gG3dPrjMapTexMtx = {
    {
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0x10000, 0,
        0, 0, 0, 0x10000,
    },
};
