#include "../../game/script_commands.h"

extern u32 gPopupSelectDialogUnite01Row24[];
extern u32 gPopupSelectFilterLevelRow16[];
extern u32 gPopupSelectJumpLimitRow23[];
extern u32 gPopupSelectFilterAttrRow17[];
extern u32 gPopupSelectFilterTypeRow18[];
extern u32 gPopupSelectFilterIcon2Row19[];
extern u32 gPopupSelectFilterEffectRow20[];
extern u32 gPopupSelectFilterFavorRow21[];
extern u32 gPopupSelectMenuRow22[];
extern u32 gPopupSelectDialogUnite01Row25[];
extern u32 gPopupSpriteShowLoop[];

u32 gPopupSpriteDispatch[17] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_CALL(gPopupSpriteDispatch[5]),
    SC_JUMP(gPopupSpriteShowLoop),

    SC_SET(46, 16),
    SC_BRANCH(SC_BRANCH_JUMP, 5, 10),
        SC_ADDRESS(gPopupSelectDialogUnite01Row24), SC_ADDRESS(gPopupSelectFilterLevelRow16),
        SC_ADDRESS(gPopupSelectJumpLimitRow23), SC_ADDRESS(gPopupSelectFilterAttrRow17), SC_ADDRESS(gPopupSelectFilterTypeRow18),
        SC_ADDRESS(gPopupSelectFilterIcon2Row19), SC_ADDRESS(gPopupSelectFilterEffectRow20), SC_ADDRESS(gPopupSelectFilterFavorRow21),
        SC_ADDRESS(gPopupSelectMenuRow22), SC_ADDRESS(gPopupSelectDialogUnite01Row25),
};
