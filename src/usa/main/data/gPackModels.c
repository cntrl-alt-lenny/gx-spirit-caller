/* Pack detail, card and opening effects. */
#include "../../game/script_assets.h"

extern char gPath_effect_pack_detail_narc[];
extern char gFile_pack_detail_mdl_bin[];

/* These three groups preserve string layout. The pack card and effect 02 each
 * use filenames from two groups in the model table below. */
struct {
    char packCard[26];
    char packCardMdl[18];
} gPath_effect_pack_card_narc = {
    "/effect/pack_card.narc.LZ",
    "pack_card_mdl.bin",
};

struct {
    char packCardMdlanm[21];
    char packEf00[27];
    char packEf00Mdl[19];
    char packEf00Mdlanm[22];
    char packEf00Matanm[22];
    char packEf00Texanm[22];
    char packEf01[27];
    char packEf01Mdl[19];
    char packEf01Mdlanm[22];
    char packEf01Matanm[22];
    char packEf01Texptn[22];
    char packEf02[27];
} gFile_pack_card_mdlanm_bin = {
    "pack_card_mdlanm.bin",
    "/effect/pack_ef_00.narc.LZ",
    "pack_ef_00_mdl.bin",
    "pack_ef_00_mdlanm.bin",
    "pack_ef_00_matanm.bin",
    "pack_ef_00_texanm.bin",
    "/effect/pack_ef_01.narc.LZ",
    "pack_ef_01_mdl.bin",
    "pack_ef_01_mdlanm.bin",
    "pack_ef_01_matanm.bin",
    "pack_ef_01_texptn.bin",
    "/effect/pack_ef_02.narc.LZ",
};

struct {
    char packEf02Mdl[19];
    char packEf02Mdlanm[22];
    char packEf02Matanm[22];
    char packEf03[27];
    char packEf03Mdl[19];
    char packEf03Mdlanm[22];
    char packEf03Matanm[22];
    char packEf03Texanm[22];
    char packEf04[27];
    char packEf04Mdl[19];
    char packEf04Mdlanm[22];
    char packEf04Matanm[22];
    unsigned char pad109[11];
} gFile_pack_ef_02_mdl_bin = {
    "pack_ef_02_mdl.bin",
    "pack_ef_02_mdlanm.bin",
    "pack_ef_02_matanm.bin",
    "/effect/pack_ef_03.narc.LZ",
    "pack_ef_03_mdl.bin",
    "pack_ef_03_mdlanm.bin",
    "pack_ef_03_matanm.bin",
    "pack_ef_03_texanm.bin",
    "/effect/pack_ef_04.narc.LZ",
    "pack_ef_04_mdl.bin",
    "pack_ef_04_mdlanm.bin",
    "pack_ef_04_matanm.bin",
};

struct PackModels gPackModels = {
    {
        { gPath_effect_pack_detail_narc, gFile_pack_detail_mdl_bin, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { gPath_effect_pack_card_narc.packCard, gPath_effect_pack_card_narc.packCardMdl,
          gFile_pack_card_mdlanm_bin.packCardMdlanm, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { gFile_pack_card_mdlanm_bin.packEf00, gFile_pack_card_mdlanm_bin.packEf00Mdl,
          gFile_pack_card_mdlanm_bin.packEf00Mdlanm, gFile_pack_card_mdlanm_bin.packEf00Matanm,
          gFile_pack_card_mdlanm_bin.packEf00Texanm, 0, 0,
          { 0, 0, 0 }, 1 },
        { gFile_pack_card_mdlanm_bin.packEf01, gFile_pack_card_mdlanm_bin.packEf01Mdl,
          gFile_pack_card_mdlanm_bin.packEf01Mdlanm, gFile_pack_card_mdlanm_bin.packEf01Matanm,
          0, gFile_pack_card_mdlanm_bin.packEf01Texptn, 0,
          { 0, 0, 0 }, 1 },
        { gFile_pack_card_mdlanm_bin.packEf02, gFile_pack_ef_02_mdl_bin.packEf02Mdl,
          gFile_pack_ef_02_mdl_bin.packEf02Mdlanm, gFile_pack_ef_02_mdl_bin.packEf02Matanm, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { gFile_pack_ef_02_mdl_bin.packEf03, gFile_pack_ef_02_mdl_bin.packEf03Mdl,
          gFile_pack_ef_02_mdl_bin.packEf03Mdlanm, gFile_pack_ef_02_mdl_bin.packEf03Matanm,
          gFile_pack_ef_02_mdl_bin.packEf03Texanm, 0, 0,
          { 0, 0, 0 }, 1 },
        { gFile_pack_ef_02_mdl_bin.packEf04, gFile_pack_ef_02_mdl_bin.packEf04Mdl,
          gFile_pack_ef_02_mdl_bin.packEf04Mdlanm, gFile_pack_ef_02_mdl_bin.packEf04Matanm, 0, 0, 0,
          { 0, 0, 0 }, 1 },
    },
};
