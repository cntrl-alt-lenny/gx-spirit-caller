#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Card_IsSpecialSummonOnly(int card);

/* targets[player] counts the monsters still to find, targets[player + 2] marks the zones
 * filled. targetIndex and dieAttempt keep the current player and who may summon. */
int Ov002_ResolveMorphingJar2(Ov002Effect *effect) {
    int i, j, side, id;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                Ov002CardWord *card = &DUEL.players[i & 1].slots[j].card;
                id = card->id;
                if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0 && Card_IsFusion(id) == 0) {
                    effect->targets[card->player]++;
                }
            }
        }
        Ov002_ReturnSlotsToDeck(effect, 0x1f001f);
        for (i = 0; i < 2; i++) {
            side = DUEL.turnPlayer ^ i;
            if (effect->targets[side] != 0) {
                Ov002_QueueDeckShuffle(side);
            }
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = DUEL.turnPlayer;
        effect->targets[2] = 0;
        effect->targets[3] = 0;
        i = Ov002_CanSpecialSummon(0);
        EFFECTS.dieAttempt = i | (Ov002_CanSpecialSummon(1) << 1);
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e: {
        Ov002Player *row;
        if (DUEL.players[EFFECTS.targetIndex & 1].deckCount != 0 &&
                effect->targets[EFFECTS.targetIndex] != 0) {
            row = &DUEL.players[EFFECTS.targetIndex & 1];
            i = row->deck[0].player;
            id = row->deck[0].id;
            side = EFFECTS.targetIndex;
            Ov002_QueueSendCardId(side, id);
            if (Ov002_IsCardVisible(side, DECK, 0) == 0) {
                Ov002_QueueFlipDeckTopDisplay(side);
            }
            Ov002_QueueShowTargetAtDeckTop(side);
            if (Card_IsMonster(id) != 0) {
                effect->targets[side]--;
                if ((int)Card_GetLevel(id) < 5 && Ov002_CanSpecialSummonCard(side, id) != 0 &&
                        Ov002_LacksSetBlockingPlayerEffect(side) != 0 &&
                        Ov002_CountFreeMonsterZones(i) > 0 && ((EFFECTS.dieAttempt >> i) & 1)) {
                    Ov002_CopyCardWord(LIST_CARDS, row->deck);
                    return 0x7d;
                }
            }
            return 0x7c;
        }
        return 0x7b;
    }
    case 0x7d: {
        /* The cast keeps the address in one register. */
        Ov002CardWord *card = (Ov002CardWord *)(void *)LIST_CARDS;
        i = card->player;
        id = card->id;
        Ov002_StartSpecialSummon(i, card, Card_IsSpecialSummonOnly(id), 1, 0);
        effect->targets[i + 2] |= 1 << Ov002_FindFreeMonsterZone(i);
        return 0x7b;
    }
    case 0x7c:
        side = EFFECTS.targetIndex;
        Ov002_SendDeckTopToGrave(side, 1, side != effect->player);
    case 0x7b:
        side = EFFECTS.targetIndex;
        if (effect->targets[side] != 0) {
            return 0x7e;
        }
        EFFECTS.targetIndex = 1 - side;
        return EFFECTS.targetIndex != DUEL.turnPlayer ? 0x7e : 0x78;
    case 0x78:
        for (i = 0; i < 2; i++) {
            side = DUEL.turnPlayer ^ i;
            Ov002_QueueShuffleMonsterSlots(side, effect->targets[side + 2]);
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
