#include "../game/ov002_effect_steps.h"
#include "../game/ov002_prompt.h"
#include "game/ov002_screen.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_IsTargetPicked(void);

/* Chooses one or two tributes, asking before the second. targets[0] and targets[1] are the slot
 * masks of the two players, targets[2] counts the tributes. */
int Ov002_StartChooseTributesAndMarkUse(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int side, area, index;
    Ov002Player *player;
    Ov002CardWord *card;

    switch (EFFECTS.startState) {
    case 0:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        effect->targets[2] = 0;
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        DUEL.dialogResult = 1;
        EFFECTS.startState++;
        return 0;
    case 2:
    case 5:
        if (DUEL.dialogResult == 0) {
            EFFECTS.startState = 7;
            return 0;
        }
        Ov002_StartSlotSelection(effect->player, 1, (int)Ov002_EffectFitsUnmarkedSlot);
        EFFECTS.startState++;
        return 0;
    case 3:
    case 6:
        if (Ov002_IsTargetPicked()) {
            side = DUEL.selectedPlayer;
            area = DUEL.selectedArea;
            index = DUEL.selectedIndex;
            player = &DUEL.players[side & 1];
            effect->targets[side] |= 1 << (area + index);
            card = &player->slots[area + index].card;
            Ov002_StartScreenCommand(SCREEN_MARK_TRIBUTE, side, area + index, COPY_AT(card));
            effect->targets[2]++;
            EFFECTS.startState++;
            return 0;
        } else {
            EFFECTS.startState -= 2;
            return 0;
        }
    case 4:
        if (effect->targets[2] >= Ov002_CountFittingSlots(effect)) {
            EFFECTS.startState = 7;
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 0;
        } else {
            Ov002_AskYesNo(0x138);
        }
        EFFECTS.startState++;
        return 0;
    case 7:
        Ov002_TributeOwnSlots(effect->player, effect->targets[0] | effect->targets[1] << 16);
        Ov002_StartMarkOncePerTurn(effect, unusedPrevious);
        return 1;
    }
    return 0;
}
