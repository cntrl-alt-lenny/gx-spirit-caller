#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_turn.h"

/* The card as the "drawn" event and its triggers receive it. */
struct DrawnCard { u32 copy:9; u32 player:1; u32 byEffect:1; u32 unk11:21; };

enum { EVENT_DRAWN = 0x19 };

extern char gOv002_Duel_DeckCount[];
extern char gOv002_Duel_GraveCount[];
extern unsigned int Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveMonstersOfIncludingBattle(int player, int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_HasPendingEffectForCopy(int val);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_AddCountersToActiveCardsOf(int player, int cardId, int amount);

/* Queues count draws for the player, with everything that reacts to a draw. reason is 0 for the
 * normal draw; otherwise the draw is by an effect, and reason is the drawing card's ID, or 1 from
 * Ov002_DrawCards. Returns 0 if count is 0, the draw is stopped, or the Deck has too few cards. */
int Ov002_QueueDrawCards(int player, int count, int reason) {
    int crushVirus, devastationVirus, special, anyWatcher, overflow;
    unsigned long offset;
    u32 other;
    int i;
    int cardId;
    Ov002CardWord *card;
    struct DrawnCard drawn, appropriated;
    crushVirus = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, CRUSH_CARD_VIRUS);
    devastationVirus = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS);
    offset = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x18d5);
    special = reason == 0x1209 ? 1 : 0;
    anyWatcher = offset | (devastationVirus | (special | crushVirus));
    offset = PLAYER_OFFSET(player);
    overflow = (u32)count > *(u32 *)(gOv002_Duel_DeckCount + offset) ? 1 : 0;
    if (count <= 0) return 0;
    if (TURN.phase != 0) {
        other = 1 - player;
        if (Ov002_CountActiveMonstersOfIncludingBattle(other, 0x178b) != 0) {
            Ov002_QueueShowActiveCardEffects(other, 0x178b);
            return 0;
        }
    } else if (player == TURN.turnPlayer) {
        if (Ov002_SlotHasCurrentTurnEffectValue(player, PLAYER_EFFECTS, PENALTY_GAME, 0) != 0) {
            Ov002_QueueShowCardEffect(1 - player, PENALTY_GAME);
            return 0;
        }
    }
    Ov002_BeginEventGroup();
    i = 0;
    if (count > 0) {
        card = (Ov002CardWord *)((char *)&DUEL + offset + 0x260);       /* the Deck */
        do {
            int command = player ? DUEL_CMD_PLAYER_BIT : 0;
            int byEffect = reason ? 1 : 0;
            command |= DUEL_CMD_DRAW_CARDS;
            Ov002_QueueCommand((u16)command, (u16)byEffect, 1, 0);
            if (!overflow) {
                drawn.player = player;
                drawn.byEffect = reason != 0;
                drawn.copy = COPY_AT(card);
                Ov002_RecordEvent(EVENT_DRAWN, *(u32 *)&drawn);
                if (anyWatcher) {
                    cardId = card->id;
                    Ov002_QueueSendCardId(player, cardId);
                    Ov002_QueueShowHandCard(player, COPY_AT(card));
                    if (crushVirus && Card_IsMonster(cardId) && Card_GetAttack(cardId) >= 1500)
                        Ov002_AddPlayerEffect(
                                player, CRUSH_CARD_VIRUS, 2, (u16)COPY_AT(card));
                    if (devastationVirus && Card_IsMonster(cardId) &&
                            Card_GetAttackOrUnknown(cardId) <= 1500) {
                        if (!Ov002_SlotHasEffectValue(
                                    player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY_AT(card)))
                            Ov002_AddPlayerEffect(
                                    player, DECK_DEVASTATION_VIRUS, 2, (u16)COPY_AT(card));
                    }
                    if (special && Card_GetType(cardId) == 0x16)
                        Ov002_AddPlayerEffect(player, 0x1209, 2, (u16)COPY_AT(card));
                }
                switch (card->id) {
                case PARASITE_PARACIDE:
                    if (Ov002_SlotHasEffectValue(
                                player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY_AT(card))) {
                        if (!Ov002_TryTriggerEffect(
                                    (((u32)player << 31) & 0x80000000) | 0x2500000 | 0x30000000 |
                                            (u16)card->id,
                                    (u16)COPY_AT(card), *(u32 *)&drawn))
                            Ov002_QueueUpdateEffectNodeToClear(
                                    player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY_AT(card));
                    }
                    break;
                case WATAPON:
                    if (reason)
                        Ov002_TryTriggerEffect(
                                (((u32)player << 31) & 0x80000000) | 0x500000 | (u16)card->id,
                                (u16)COPY_AT(card), 0);
                    break;
                }
            }
            card++;
            i++;
        } while (i < count);
    }
    Ov002_EndEventGroup();
    if (overflow) return 0;
    Ov002_AddCountersToActiveCardsOf(player, SOLEMN_WISHES, 1);
    other = 1 - player;
    {
        /* The other player's Appropriate. */
        Ov002CardWord *source;
        u32 triggerBase;
        int slot;
        source = (Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(other) + 0x94);
        triggerBase = CARD_TRIGGER(TRIGGER_BITS(EVENT_DRAWN), other, 0, 0);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++,
                source = (Ov002CardWord *)((char *)source + sizeof(Ov002Slot))) {
            if (Ov002_IsCardActiveAt(other, slot, APPROPRIATE)) {
                appropriated.player = player;
                appropriated.byEffect = 1;
                appropriated.copy = 0;
                u32 trigger =
                        triggerBase | ((u32)((unsigned long long)slot << 16) & 0x1f0000);
                Ov002_TryTriggerEffect(trigger | (u16)source->id, (u16)COPY_AT(source),
                        *(u32 *)&appropriated);
            }
        }
    }
    if (reason) {
        int amount;
        int slot;
        Ov002CardWord *source;
        char *row;
        int side = 0;
        /* A byte for each player drawing. */
        amount = count << (player * 8);
        for (; side < 2; side++) {
            source = (Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(side) + 0x94);
            row = (char *)&DUEL + PLAYER_OFFSET(side) + 0x64;   /* steps with source */
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                    source = (Ov002CardWord *)((char *)source + sizeof(Ov002Slot)),
                    row += sizeof(Ov002Slot), slot++) {
                if (source->id == 0x1802 && *(u16 *)(row + 0x38) != 0 &&
                        !((*(u32 *)(row + 0x40) >> 1 | *(u32 *)(row + 0x40) >> 2) & 1))
                    Ov002_QueueAddSlotEffect(side, slot, 0x1802, 1, (u16)amount);
            }
        }
    }
    if (!reason && Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1911)) {
        Ov002CardWord *source;
        u32 triggerBase;
        int slot;
        source = (Ov002CardWord *)((char *)&DUEL + offset + 0x30);
        triggerBase = CARD_TRIGGER(TRIGGER_BITS(EVENT_DRAWN), player, 0, 0);
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++,
                source = (Ov002CardWord *)((char *)source + sizeof(Ov002Slot))) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1911))
                Ov002_TryTriggerEffect(
                        triggerBase | ((u32)((unsigned long long)slot << 16) & 0x1f0000) | 0x1911,
                        (u16)COPY_AT(source), 0);
        }
    }
    if (TURN.phase == 0 && TURN.turnPlayer == player) {
        char *row;
        Ov002CardWord *source;
        u32 triggerBase;
        char *base;
        int slot;
        base = (char *)&DUEL + offset;
        anyWatcher = (((u32)player << 31) & 0x80000000);     /* now the trigger's player bit */
        {
            row = base + 0x64;                                  /* steps with source */
            source = (Ov002CardWord *)(base + 0x94);
            triggerBase = anyWatcher | 0x200000;
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++, row += sizeof(Ov002Slot),
                    source = (Ov002CardWord *)((char *)source + sizeof(Ov002Slot))) {
                if (Ov002_IsCardActiveAt(player, slot, HEART_OF_THE_UNDERDOG) &&
                        !((*(u32 *)(row + 0x40) >> 5) & 1)) {
                    if (Ov002_TryTriggerEffect(triggerBase |
                                ((u32)((unsigned long long)slot << 16) & 0x1f0000) |
                                HEART_OF_THE_UNDERDOG,
                                (u16)COPY_AT(source), 0))
                        Ov002_QueueSetSlotFlag(player, slot, 5, 1);
                }
            }
        }
        {
            /* Each unused Destiny Hero - Dasher in the Grave. player now counts the entries. */
            int copy;
            Ov002CardWord *entry;
            u32 trigger;
            player = 0;
            if ((u32)player < *(u32 *)(gOv002_Duel_GraveCount + offset)) {
                entry = (Ov002CardWord *)(base + 0x418);
                trigger = anyWatcher | 0x4e1a61;    /* Dasher's trigger, from the Grave */
                do {
                    copy = COPY_AT(entry);
                    if (entry->id == DESTINY_HERO_DASHER && !entry->used &&
                            !Ov002_HasPendingEffectForCopy(copy))
                        Ov002_TryTriggerEffect(trigger, (u16)copy, 0);
                    player++;
                    entry++;
                } while ((u32)player < *(u32 *)(base + 0x14));      /* graveCount */
            }
        }
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_IsCardActiveAt(other, i, SILENT_MAGICIAN_LV4))
            Ov002_QueueAddSlotEffect(other, i, SILENT_MAGICIAN_LV4, 3, 0);
    }
    return 1;
}
