#include "../game/ov002_effect_steps.h"

struct Ov002Self;

extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_IsOwnOccupiedMonsterSlot(struct Ov002Self *self, int player, int idx);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

/* While the player has the effect of card 0x14a0 the cards come from their monsters instead of
 * their graveyard, up to three. targets[0] counts them. */
int Ov002_StartRemoveFromFieldOrGrave(Ov002Effect *effect, Ov002Effect *previous) {
    int fromField;
    u32 i;

    fromField = Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14a0);
    if (EFFECTS.startState == 0) {
        Ov002_StartMarkOncePerTurn(effect, previous);
        effect->targets[0] = 0;
        if (!Ov002_CanRemoveFromGrave(effect->player, effect->player)) {
            return -1;
        }
        if (!fromField) {
            if (!Ov002_CountListableCards(effect->player, effect->id, 0)) {
                return -1;
            }
        }
    }
    if (fromField) {
        switch (EFFECTS.startState) {
        case 0:
            Ov002_QueueShowCardEffect(effect->player, 0x14a0);
            Ov002_ShowPrompt(effect->player, 0x50);
            EFFECTS.startState++;
            return 0;
        case 1:
            if (!Ov002_CountMonsters(effect->player)) {
                return 1;
            }
            Ov002_StartSlotSelection(effect->player, effect->id,
                    (int)Ov002_IsOwnOccupiedMonsterSlot);
            EFFECTS.startState++;
            return 0;
        case 2:
            if (Ov002_IsTargetPicked()) {
                Ov002_RemoveSlotFromPlay(effect, DUEL.selectedPlayer,
                        DUEL.selectedArea + DUEL.selectedIndex, 0);
                effect->targets[0]++;
                if (effect->targets[0] == 3) {
                    return 1;
                }
                EFFECTS.startState--;
            } else {
                if (effect->targets[0] != 0) {
                    return 1;
                }
            }
            return 0;
        }
    } else {
        switch (EFFECTS.startState) {
        case 0:
            Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
            EFFECTS.startState++;
            return 0;
        case 1:
            Ov002_OpenCardList(effect->player, 0x2a, effect->id, 0);
            EFFECTS.startState++;
            return 0;
        case 2:
            for (i = 0; i < DUEL.dialogResult; i++) {
                Ov002CardWord *card = Ov002_GetListCardByOrder(i + 1);
                Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, card, 0);
            }
            effect->targets[0] = DUEL.dialogResult;
            EFFECTS.startState++;
            return 0;
        }
    }
    return 1;
}
