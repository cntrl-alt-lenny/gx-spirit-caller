#include "game/ov002_choice_ids.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

enum {
    ECTOPLASMER = 0x12dc,
    CREATURE_SWAP = 0x142a,
    BUBBLE_CRASH = 0x1516,
    DARK_COFFIN = 0x1544,
    SPATIAL_COLLAPSE = 0x16df
};

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_GetCardCopyAt(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int command, int args, int, int);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern int Ov002_FilterEctoplasmerTribute(int player, int area, int index);
extern int Ov002_FilterControlExchangeMonster(int player, int area, int index);
extern int Ov002_FilterRequestPlayerMonster(int player, int area, int index);
extern int Ov002_FilterInfernoRecklessSummonMonster(int player, int area, int index);
extern int Ov002_FilterBubbleCrashCard(int player, int area, int index);
extern int Ov002_FilterSpatialCollapseCard(int player, int area, int index);
extern int Ov002_FilterPatricianOfDarknessTarget(int player, int area, int index);

/* Return the packed location first, followed by the copy key. */
int Ov002_RunEffectTargetRequest(int player, int effectId, int argument) {
    int side, slot, area, index;
    /* The effects listed below replace this. For any other, the number itself would be called. */
    int (*filter)(int, int, int) = (int (*)(int, int, int))argument;
    switch (TURN.requestState) {
    case 0:
        switch (effectId) {
        case ECTOPLASMER:
            Ov002_ShowPrompt(player, MSG_CHOOSE_TRIBUTE);
            filter = Ov002_FilterEctoplasmerTribute;
            break;
        case EFFECT_KEY_OPPONENT_CHOICE:
            BATTLE.player = 1 - player;
            BATTLE.slot = REQUEST.values[1];
            Ov002_StartScreenCommand(SCREEN_CHOOSE_TARGET, REQUEST.values[1], player, -1);
            Ov002_StartScreenCommand(10, 0, 0, 0);
            Ov002_ShowPrompt(player, 0xde);
            filter = Ov002_FilterPatricianOfDarknessTarget;
            break;
        case CREATURE_SWAP:
        case 0x18b5:
            Ov002_ShowPrompt(player, 0x95);
            filter = Ov002_FilterControlExchangeMonster;
            break;
        case BUBBLE_CRASH:
            filter = Ov002_FilterBubbleCrashCard;
            break;
        case SPIRIT_S_INVITATION:
            Ov002_ShowPrompt(player, MSG_MONSTER_TO_HAND);
            filter = Ov002_FilterRequestPlayerMonster;
            break;
        case DARK_COFFIN:
        case PINEAPPLE_BLAST:
            Ov002_ShowPrompt(player, 0x7b);
            filter = Ov002_FilterRequestPlayerMonster;
            break;
        case SPATIAL_COLLAPSE:
            filter = Ov002_FilterSpatialCollapseCard;
            break;
        case INFERNO_RECKLESS_SUMMON:
            Ov002_ShowPrompt(player, 0x7c);
            filter = Ov002_FilterInfernoRecklessSummonMonster;
            break;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(player, effectId, filter);
        } else {
            Ov002_StartKind7LocalSelection(filter);
        }
        TURN.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            area = TURN.selectedArea;
            index = TURN.selectedIndex;
            side = TURN.selectedPlayer;
            slot = area + index;
            REQUEST.reply[0] = (u8)side | ((u8)slot << 8);
            REQUEST.reply[1] = Ov002_GetCardCopyAt(side, area, index);
            TURN.requestState++;
            return 0;
        } else {
            TURN.requestState--;
        }
        return 0;
    default:
        return 1;
    }
}
