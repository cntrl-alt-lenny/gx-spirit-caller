#include "../../game/script_assets.h"

#pragma pool_strings on

char data_020c6e40[] = "/effect/pack_ef_00.narc.LZ";
static struct {
    char model[sizeof("pack_ef_00_mdl.bin")];
    char nodes[sizeof("pack_ef_00_mdlanm.bin")];
} modelFiles = { "pack_ef_00_mdl.bin", "pack_ef_00_mdlanm.bin" };

static char animations[][sizeof("pack_ef_00_matanm.bin")] = {
    "pack_ef_00_matanm.bin",
    "pack_ef_00_texanm.bin",
};

__declspec(align(16)) struct StaffRollModel gStaffRollPairGamePairMarkModel = {
    { data_020c6e40, modelFiles.model, modelFiles.nodes, animations[0], animations[1],
      0, 0, { 0, 0, 0 }, 0 },
};
