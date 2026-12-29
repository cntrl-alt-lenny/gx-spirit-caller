#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };

static inline int addTarget(Ov002Selection *state, u16 *list, int player, int slot) {
    list[state->count] = (u8)player | ((u8)slot << 8);
    return ++state->count >= Ov002_GetSpecialSummonTributeCount(state->card);
}

int Ov002_ChooseMultiSpecialSummonTributes(void) {
    int cardId = SUMMON.card;
    int (*filter)(int, int, int) = Ov002_FilterSpecialSummonTribute;
    switch (cardId) {
    case 0x1a65:
        filter = Ov002_FilterTributeForCard6757;
        break;
    }
    switch (SUMMON.phase) {
    case 0:
        SUMMON.count = 0;
        Ov002_ShowPrompt(SUMMON.player, MSG_CHOOSE_TRIBUTE);
        SUMMON.phase++;
        return 0;
    case 1:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, cardId, filter);
        } else {
            Ov002_StartKind7LocalSelection(filter);
        }
        SUMMON.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            if (addTarget(&SUMMON, SUMMON.list, player, slot)) {
                return 1;
            }
            SUMMON.phase--;
            return 0;
        }
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        return -1;
    }
    return 0;
}
