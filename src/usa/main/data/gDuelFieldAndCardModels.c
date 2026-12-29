#include "../../game/script_assets.h"

#pragma pool_strings on

#define MODEL_PATHS(name) struct { \
    char archive[sizeof("/effect/" name ".narc.LZ")]; \
    char model[sizeof(name "_mdl.bin")]; \
}
#define MODEL_FILES(name) { "/effect/" name ".narc.LZ", name "_mdl.bin" }

char gPath_effect_f0001_narc[] = "/effect/f0001.narc.LZ";
static struct {
    char model[sizeof("f0001_mdl.bin")];
    MODEL_PATHS("f0001_hikari") f0001Hikari;
    MODEL_PATHS("fld_01") fld01;
    MODEL_PATHS("fld_03") fld03;
    MODEL_PATHS("fld_09") fld09;
    MODEL_PATHS("fld_11") fld11;
    MODEL_PATHS("fld_19") fld19;
    MODEL_PATHS("fld_20") fld20;
    MODEL_PATHS("card_deck") cardDeck;
    MODEL_PATHS("detail_base") detailBase;
} field = {
    "f0001_mdl.bin",
    MODEL_FILES("f0001_hikari"),
    MODEL_FILES("fld_01"),
    MODEL_FILES("fld_03"),
    MODEL_FILES("fld_09"),
    MODEL_FILES("fld_11"),
    MODEL_FILES("fld_19"),
    MODEL_FILES("fld_20"),
    MODEL_FILES("card_deck"),
    MODEL_FILES("detail_base"),
};

__declspec(align(16)) struct FieldModels gDuelFieldAndCardModels = {
    {
        { gPath_effect_f0001_narc, field.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.f0001Hikari.archive, field.f0001Hikari.model, 0, 0,
          0, 0, 0, { 0, -224, 0 }, 1 },
        { field.fld01.archive, field.fld01.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.fld03.archive, field.fld03.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.fld09.archive, field.fld09.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.fld11.archive, field.fld11.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.fld19.archive, field.fld19.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.fld20.archive, field.fld20.model, 0, 0,
          0, 0, 0, { 0, -32, 0 }, 1 },
        { field.cardDeck.archive, field.cardDeck.model, 0, 0,
          0, 0, 0, { 0, 0, 0 }, 1 },
        { field.detailBase.archive, field.detailBase.model, 0, 0,
          0, 0, 0, { 0, 0, 0 }, 1 },
    },
};
