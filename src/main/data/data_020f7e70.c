/* Two detail base models shared by the picture scripts. */
#include "game/script_assets.h"

extern char data_020f7e00[];
extern char data_020f7e1c[];

/* Packed strings. The descriptors below select the files for each asset. */
struct {
    char detailBaseP[30];
    char detailBasePMdl[22];
    unsigned char pad34[12];
} data_020f7e30 = {
    "/effect/detail_base_p.narc.LZ",
    "detail_base_p_mdl.bin",
};

struct DetailModels data_020f7e70 = {
    {
        { data_020f7e00, data_020f7e1c, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { data_020f7e30.detailBaseP, data_020f7e30.detailBasePMdl, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
    },
};
