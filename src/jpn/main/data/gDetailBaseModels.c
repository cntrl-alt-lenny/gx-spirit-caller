/* Two detail base models shared by the picture scripts. */
#include "../../game/script_assets.h"

extern char gPath_effect_detail_base_narc[];
extern char gFile_detail_base_mdl_bin[];

/* Packed strings. The descriptors below select the files for each asset. */
struct {
    char detailBaseP[30];
    char detailBasePMdl[22];
    unsigned char pad34[12];
} gDetailBasePModelFiles = {
    "/effect/detail_base_p.narc.LZ",
    "detail_base_p_mdl.bin",
};

struct DetailModels gDetailBaseModels = {
    {
        { gPath_effect_detail_base_narc, gFile_detail_base_mdl_bin, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { gDetailBasePModelFiles.detailBaseP, gDetailBasePModelFiles.detailBasePMdl, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
    },
};
