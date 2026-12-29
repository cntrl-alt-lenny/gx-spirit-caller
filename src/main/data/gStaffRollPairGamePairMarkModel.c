#include "game/script_assets.h"

#pragma pool_strings on

static char archive[] = "/effect/pack_ef_00.narc.LZ";
static struct {
    char model[sizeof("pack_ef_00_mdl.bin")];
    char nodes[sizeof("pack_ef_00_mdlanm.bin")];
} modelFiles = { "pack_ef_00_mdl.bin", "pack_ef_00_mdlanm.bin" };

static char animations[][sizeof("pack_ef_00_matanm.bin")] = {
    "pack_ef_00_matanm.bin",
    "pack_ef_00_texanm.bin",
};

__declspec(align(16)) struct StaffRollModel gStaffRollPairGamePairMarkModel = {
    { archive, modelFiles.model, modelFiles.nodes, animations[0], animations[1],
      0, 0, { 0, 0, 0 }, 0 },
};
