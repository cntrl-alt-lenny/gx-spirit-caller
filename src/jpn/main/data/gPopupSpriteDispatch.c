#include "../../game/picture_scripts.h"
#include "../../game/script_commands.h"

u32 gPopupSpriteDispatch[17] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_CALL(gPopupSpriteDispatch[5]),
    SC_JUMP(gPopupSpriteShowLoop),

    SC_SET(46, 16),
    SC_BRANCH(SC_BRANCH_JUMP, 5, 10),
        SC_ADDRESS(gPopupSelectMenuRow24), SC_ADDRESS(gPopupSelectSortRow16),
        SC_ADDRESS(gPopupSelectFilterFavorRow23), SC_ADDRESS(gPopupSelectFilterFrameRow17), SC_ADDRESS(gPopupSelectFilterLevelRow18),
        SC_ADDRESS(gPopupSelectFilterAttrRow19), SC_ADDRESS(gPopupSelectFilterTypeRow20), SC_ADDRESS(gPopupSelectFilterIcon2Row21),
        SC_ADDRESS(gPopupSelectFilterEffectRow22), SC_ADDRESS(gPopupSelectJumpLimitRow25),
};
