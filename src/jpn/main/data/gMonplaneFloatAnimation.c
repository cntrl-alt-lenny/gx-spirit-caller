/* The basic float animation used by the detail and battle scripts. */
#include "../../game/script_assets.h"

extern char gPath_monplane_basic_float_narc[];
extern char gFile_basic_float_mdl_bin[];
extern char gFile_basic_float_mdlanm_bin[];

struct FloatAnimation gMonplaneFloatAnimation = {
    { gPath_monplane_basic_float_narc, gFile_basic_float_mdl_bin, gFile_basic_float_mdlanm_bin, 0, 0, 0, 0, { 0, 0, 0 }, 1 },
};
