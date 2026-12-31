/* The basic float animation used by the detail and battle scripts. */
#include "../../game/script_assets.h"
#include "../../game/monster_file_names.h"

#define FILES gPath_monplane_m4007_anm_narc.floating

struct FloatAnimation gMonplaneFloatAnimation = {
    { FILES.basicFloatArchive, FILES.basicFloatModel, FILES.basicFloatNodes, 0, 0, 0, 0,
      { 0, 0, 0 }, 1 },
};
