#include "../game/ov002_player_fields.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Keep the byte offsets for handCount to match the indexed loads. */
#define HAND_COUNT(player) (*(u32 *)((char *)gOv002_HandCounts + PLAYER_OFFSET(player)))

extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);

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
        EFFECTS.dieAttempt = Ov002_CanSpecialSummon(0) | Ov002_LacksSetBlockingPlayerEffect(0);
        EFFECTS.dieAttempt |= (Ov002_CanSpecialSummon(1) | Ov002_LacksSetBlockingPlayerEffect(1)) << 1;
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
