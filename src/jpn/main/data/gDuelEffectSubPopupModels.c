/* Monster models selected by the duel popup script. The same list gives the packed
 * names and the pointers to them. Only six models have a second animation. */
#include "../../game/script_assets.h"

#pragma pool_strings on

/* Both lists form one table. The split at m5000 has no known meaning in the game. */
#define FIRST_MODELS(MODEL, COLOUR, MATRIX) \
    MODEL(first, m4010) \
    MODEL(first, m4028) \
    MODEL(first, m4041) \
    MODEL(first, m4045) \
    MODEL(first, m4047) \
    MODEL(first, m4068) \
    MODEL(first, m4088) \
    MODEL(first, m4385) \
    MODEL(first, m4386) \
    MODEL(first, m4397) \
    MODEL(first, m4737) \
    MODEL(first, m4748) \
    MODEL(first, m4749) \
    MODEL(first, m4758) \
    MODEL(first, m4766) \
    MODEL(first, m4767) \
    MODEL(first, m4768) \
    MODEL(first, m4773) \
    MODEL(first, m4790) \
    COLOUR(first, m4998) \
    MODEL(first, m4999)

#define LATER_MODELS(MODEL, COLOUR, MATRIX) \
    COLOUR(later, m5000) \
    MODEL(later, m5004) \
    MODEL(later, m5063) \
    MODEL(later, m5069) \
    MODEL(later, m5094) \
    MODEL(later, m5165) \
    MODEL(later, m5222) \
    MODEL(later, m5234) \
    MODEL(later, m5239) \
    MODEL(later, m5242) \
    MATRIX(later, m5292) \
    MODEL(later, m5450) \
    MODEL(later, m5451) \
    MATRIX(later, m5496) \
    MODEL(later, m5628) \
    COLOUR(later, m5697) \
    MODEL(later, m5701) \
    MODEL(later, m5869) \
    MODEL(later, m6082) \
    MODEL(later, m6100) \
    MODEL(later, m6166) \
    MODEL(later, m6170) \
    MODEL(later, m6292) \
    MODEL(later, m6293) \
    MODEL(later, m6405) \
    COLOUR(later, m6467) \
    MODEL(later, m6485) \
    MODEL(later, m6540) \
    MODEL(later, m6563) \
    MODEL(later, m6564) \
    MODEL(later, m6565) \
    MODEL(later, m6739) \
    MODEL(later, m6777) \
    MODEL(later, m6833)

typedef struct {
    char archive[sizeof("/monmodel/m4007.narc.LZ")];
    char model[sizeof("m4007_mdl.bin")];
    char nodes[sizeof("m4007_mdlanm.bin")];
} PopupPaths;

#define PATHS(group, id) PopupPaths id;
#define EXTRA_PATH(group, id) PATHS(group, id) char id##Extra[sizeof(#id "_matanm.bin")];

#define FILES(group, id) { "/monmodel/" #id ".narc.LZ", #id "_mdl.bin", #id "_mdlanm.bin" },
#define COLOUR_FILES(group, id) FILES(group, id) #id "_matanm.bin",
#define MATRIX_FILES(group, id) FILES(group, id) #id "_texanm.bin",

char gPath_monmodel_m4007_narc[] = "/monmodel/m4007.narc.LZ";
static struct {
    char model[sizeof("m4007_mdl.bin")];
    char nodes[sizeof("m4007_mdlanm.bin")];
    FIRST_MODELS(PATHS, EXTRA_PATH, EXTRA_PATH)
} first = {
    "m4007_mdl.bin",
    "m4007_mdlanm.bin",
    FIRST_MODELS(FILES, COLOUR_FILES, MATRIX_FILES)
};

static struct {
    LATER_MODELS(PATHS, EXTRA_PATH, EXTRA_PATH)
} later = {
    LATER_MODELS(FILES, COLOUR_FILES, MATRIX_FILES)
};

#define ENTRY(paths, colour, matrix) \
    { paths.archive, paths.model, paths.nodes, colour, matrix, 0, 0, { 0, 0, 0 }, 1 },
#define MODEL(group, id) ENTRY(group.id, 0, 0)
#define COLOUR(group, id) ENTRY(group.id, group.id##Extra, 0)
#define MATRIX(group, id) ENTRY(group.id, 0, group.id##Extra)

__declspec(align(16)) ScriptModelData gDuelEffectSubPopupModels[] = {
    { gPath_monmodel_m4007_narc, first.model, first.nodes, 0, 0, 0, 0, { 0, 0, 0 }, 1 },
    FIRST_MODELS(MODEL, COLOUR, MATRIX)
    LATER_MODELS(MODEL, COLOUR, MATRIX)
};
