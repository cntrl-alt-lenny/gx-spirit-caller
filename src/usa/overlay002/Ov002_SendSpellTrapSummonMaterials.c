#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterSpellTrapSummonMaterial(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_SendSpellTrapSummonMaterials(void) {
    switch (SUMMON.phase) {
    case 0:
        SUMMON.count = 0;
        Ov002_ShowPrompt(SUMMON.player, MSG_SEND_TO_GRAVE);
    case 2:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterSpellTrapSummonMaterial);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterSpellTrapSummonMaterial);
        }
        SUMMON.phase = 1;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int limit;
            SUMMON.list[SUMMON.count++] =
                    (u8)DUEL.selectedPlayer | ((u8)(DUEL.selectedArea + DUEL.selectedIndex) << 8);
            switch (SUMMON.card) {
            case 0x19c8:
                limit = 2;
                break;
            default:
                limit = 3;
                break;
            }
            if (SUMMON.count >= limit) {
                SUMMON.phase = 10;
                return 0;
            }
            SUMMON.phase++;
            return 0;
        }
        return -1;
    case 10: {
        Ov002Effect card = {0};
        int i;
        int slotMask = 0;
        card.player = SUMMON.player;
        for (i = 0; i < SUMMON.count; i++) {
            u16 location = SUMMON.list[i];
            slotMask |= 1 << ((u8)(location >> 8) + ((u8)location << 4));
        }
        Ov002_SendSlotsToGrave(&card, slotMask);
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    }
    case 11:
        return 1;
    }
    return 0;
}
