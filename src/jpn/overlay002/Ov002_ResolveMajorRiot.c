#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern char gOv002_HandCounts[]; /* handCount of player 0 */
#define HAND_COUNT(player) (*(u32 *)(gOv002_HandCounts + PLAYER_OFFSET(player)))

extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_LacksPlayerEffect1A1B(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);
extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

/* Asks to return all monsters to the hands; Fusion Monsters go to the extra deck. Then each player
 * summons at most as many as they own of those that left, without tokens and Fusion Monsters. It
 * ends early without a free zone or a hand card that fits.
 * targets[player] counts the summons left, targets[player + 2] marks the zones filled.
 * targetIndex counts the players done, dieAttempt has a bit for each player who may summon. */
int Ov002_ResolveMajorRiot(Ov002Effect *effect) {
    int player = DUEL.turnPlayer ^ EFFECTS.targetIndex;
    int i, j, mask, id, offset;
    Ov002Slot *slot;
    Ov002Player *row;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->effectNegated) {
            return 0;
        }
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        effect->targets[3] = 0;
        effect->targets[2] = 0;
        mask = Ov002_ReturnSlotsToHand(effect, 0x1f001f);
        for (i = 0, offset = 0; i < 2; i++, offset += 16) {
            slot = DUEL.players[i & 1].slots;
            for (j = 0; j < MONSTER_SLOTS; j++, slot++) {
                if (mask & (1 << (j + offset))) {
                    id = slot->card.id;
                    if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0 &&
                            Card_IsFusion(id) == 0) {
                        effect->targets[slot->card.player]++;
                    }
                }
            }
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = 0;
        EFFECTS.dieAttempt = Ov002_CanSpecialSummon(0) | Ov002_LacksPlayerEffect1A1B(0);
        EFFECTS.dieAttempt |= (Ov002_CanSpecialSummon(1) | Ov002_LacksPlayerEffect1A1B(1)) << 1;
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        if (effect->targets[player] != 0 && Ov002_CountFreeMonsterZones(player) != 0 &&
                ((EFFECTS.dieAttempt >> player) & 1)) {
            j = 0;
            if (j < HAND_COUNT(player)) {
                row = &DUEL.players[player & 1];
                do {
                    if (Ov002_ListCards(player, effect->id, j)) {
                        return 0x7d;
                    }
                } while (++j < row->handCount);
            }
            Ov002_QueueSetHandOpen(player, 1);
            return 0x79;
        }
        return 0x78;
    case 0x7d:
        Ov002_RequestCardPrompt(player, effect->id);
        return 0x7c;
    case 0x7c:
        j = 0;
        if (j < HAND_COUNT(player)) {
            row = &DUEL.players[player & 1];
            do {
                if (Ov002_ListCards(player, effect->id, j)) {
                    Ov002_RequestChooseHandCard(player, effect->id);
                    return 0x7b;
                }
            } while (++j < row->handCount);
        }
        Ov002_QueueSetHandOpen(player, 1);
        return 0x79;
    case 0x7b:
        Ov002_StartSpecialSummon(player, &DUEL.players[player & 1].hand[DUEL.replyValues[0]], 0, 1,
                0);
        effect->targets[player + 2] |= 1 << Ov002_FindFreeMonsterZone(player);
        effect->targets[player]--;
        return effect->targets[player] != 0 ? 0x7c : 0x78;
    case 0x79:
        Ov002_RequestCardPromptWithValue(1 - player, effect->id, 1);
        return 0x78;
    case 0x78:
        Ov002_QueueSetHandOpen(player, 0);
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex < 2 ? 0x7e : 0x77;
    case 0x77:
        for (i = 0; i < 2; i++) {
            player = DUEL.turnPlayer ^ i;
            Ov002_QueueShuffleMonsterSlots(player, effect->targets[player + 2]);
        }
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
