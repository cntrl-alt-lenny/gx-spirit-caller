/* Detail, book and activation models. */
#include "../../game/script_assets.h"

#pragma pool_strings on

#define MODEL_PATHS(name) struct { \
    char archive[sizeof("/effect/" name ".narc.LZ")]; \
    char model[sizeof(name "_mdl.bin")]; \
}
#define MODEL_FILES(name) { "/effect/" name ".narc.LZ", name "_mdl.bin" }

struct {
    MODEL_PATHS("detail_base") detailBase;
    MODEL_PATHS("detail_base_p") detailBaseP;
    MODEL_PATHS("pack_detail") packDetail;
    MODEL_PATHS("book") book;
    char bookNodes[sizeof("book_mdlanm.bin")];
} data_020fa030 = {
    MODEL_FILES("detail_base"),
    MODEL_FILES("detail_base_p"),
    MODEL_FILES("pack_detail"),
    MODEL_FILES("book"),
    "book_mdlanm.bin",
};

static struct {
    MODEL_PATHS("activate") activate;
    MODEL_PATHS("activate_g") activateG;
    MODEL_PATHS("activate_f") activateF;
    MODEL_PATHS("activate_i") activateI;
    MODEL_PATHS("activate_s") activateS;
} activation = {
    MODEL_FILES("activate"),
    MODEL_FILES("activate_g"),
    MODEL_FILES("activate_f"),
    MODEL_FILES("activate_i"),
    MODEL_FILES("activate_s"),
};

__declspec(align(16)) struct SharedCardModels gSharedCardModels = {
    {
        { data_020fa030.detailBase.archive, data_020fa030.detailBase.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { data_020fa030.detailBaseP.archive, data_020fa030.detailBaseP.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { data_020fa030.packDetail.archive, data_020fa030.packDetail.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { data_020fa030.book.archive, data_020fa030.book.model, data_020fa030.bookNodes, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { activation.activate.archive, activation.activate.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { activation.activateG.archive, activation.activateG.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { activation.activateF.archive, activation.activateF.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { activation.activateI.archive, activation.activateI.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
        { activation.activateS.archive, activation.activateS.model, 0, 0, 0, 0, 0,
          { 0, 0, 0 }, 1 },
    },
};
