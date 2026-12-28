#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Field { u32 value; char pad[sizeof(Ov002Slot) - sizeof(u32)]; };
struct Row { struct Field cells[12]; char pad[sizeof(Ov002Player) - 12 * sizeof(Ov002Slot)]; };
struct Count { int count; char pad[sizeof(Ov002Player) - sizeof(int)]; };
extern struct Count gOv002_HandCounts[], gOv002_Duel_GraveCount[];
struct Status { int monsterType; char pad[sizeof(Ov002BattleCard) - sizeof(int)]; };
extern struct Status gOv002_BattleSides_Type[];
extern struct Row gOv002_Duel_SlotCounter[];
#include "../game/ov002_turn.h"
extern Ov002Node gOv002_Duel_EffectNodes[];
extern unsigned int Card_GetType(int id), Card_GetIcon(int id);
extern int Card_IsMonster(int id), Card_IsFusion(int id), Card_IsToken(int id), Card_IsSpirit(int id),
        Card_IsArchfiend(int id), Card_IsDestinyHero(int id), Card_IsRoid(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern u16 Ov002_GetLinkedBattleSlot(int sourcePlayer, int sourceSlot);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId), Ov002_SlotHasEffect(int player,
        int slot, int effectId), Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value),
        Ov002_CopyHasEffect(int copy, int effectId);
extern Ov002Node *Ov002_FindNodeWhereFromSlot(Ov002Slot *slot,
        int (*test)(Ov002Node *, void *), void *context);
extern int Ov002_GetSlotCardId(int player, int slot), Ov002_FindInDeckById(int player, int),
        Ov002_IsCardActiveAt(int player, int slot, int id), Ov002_CountActiveCardsOf(int player, int id,
        int except);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);
extern int Ov002_TryTriggerLinkedNitroUnit(Ov002Node *p, void *context);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_AddCountersToActiveCards(int cardId, int amount), Ov002_QueueMarkPlayerActiveCardsById(int player,
        int cardId), Ov002_QueueMarkBothPlayersActiveCardsById(int cardId);
#define HALF(p, o) (*(u16 *)((p)+(o)))
#define SLOT_CARD(p, i) (&SLOT(p, i).card)
#define TOKEN(p) ((u16)((p)->player+(p)->index*2))
#define PACK(s, t, k, id, mode) ((((u32)(s)<<31 & 0x80000000)|((u32)(t)<<25 & 0x7e000000)|(mode))|((u32)(k)<<16 & 0x1f0000)|(u16)(id))

void Ov002_HandleSlotDepartureEffects(SlotDepartureEvent event, Ov002Slot *self, int causeId,
        u32 flags) {
    int side = event.controller;
    int departureSlot = event.slot;
    int id = self->card.id;
    int owner = self->card.player;
    int copyIndex = self->card.index;
    int copy = owner + copyIndex * 2;
    int opposing = event.sourcePlayer != event.controller;
    int checkEffects = !event.skipCheck;
    int toGrave = event.destination == GRAVE;
    int countsAsDestroyed = event.countsAsDestroyed;
    int battleLoss = event.battleLoss;
    int f19 = (flags & 0x80000) != 0;
    int f20 = (flags & 0x100000) != 0;
    int f21 = (flags & 0x200000) != 0;
    int f22 = (flags & 0x400000) != 0;
    int result = 0;
    int eventType = event.battleLoss ? EVENT_DESTROYED : EVENT_SLOT_DEPARTURE;
    int monsterType;
    int p, effectAllowed;
    Ov002CardWord *card;
    Ov002Node *node;
    u32 value;
    int i, j;

    if (battleLoss) {
        monsterType = gOv002_BattleSides_Type[BATTLE.sides[1].packed == copy].monsterType;
    } else {
        monsterType = Ov002_GetSlotType(side, departureSlot);
    }

    switch (id) {
    case 0xfd6:
    case AXE_OF_DESPAIR:
    case 0x10dd:
    case 0x10df:
    case 0x10e0:
    case 0x10e7:
    case 0x11e4:
    case 0x13e9:
    case 0x1467:
    case 0x15b9:
    case 0x16cc:
    case 0x1796:
    case 0x17a5:
    case 0x1946:
        result = checkEffects && toGrave;
        break;
    case 0x12a4:
        result = checkEffects && toGrave && owner == side;
        break;
    case 0x1a8e:
        result = checkEffects && toGrave && !battleLoss;
        break;
    case 0x191a:
        result = self->faceUp && checkEffects && toGrave && (!battleLoss ||
                BATTLE.revealedId != id);
        break;
    case 0x1a90:
        if (!battleLoss) {
            break;
        }
    case 0x1174:
    case 0x133b:
        if (checkEffects && toGrave) {
            if ((battleLoss && BATTLE.revealedId == id) || ((self->flags >> 5) & 1)) {
                result = 1;
            } else if (Ov002_SlotHasEffect(side, departureSlot, 0x1174)) {
                result = 1;
                event.raw |= 0x800000;
            }
        }
        break;
    case 0x1185:
    case 0x12a2:
    case 0x1309:
    case 0x13e3:
    case 0x1687:
    case 0x16f5:
    case 0x17c5:
    case 0x19fe:
        result = toGrave;
        break;
    case 0x1294:
        result = countsAsDestroyed;
        break;
    case 0x165c:
        result = f19 && countsAsDestroyed && toGrave && Ov002_GetEquippedSlot(side,
                departureSlot) != 0xffff && !(TURN.flags & 1);
        break;
    case 0x14e9:
    case GRANADORA:
    case 0x1aba:
        result = countsAsDestroyed && toGrave;
        break;
    case 0x1a8f:
        result = countsAsDestroyed && toGrave && !battleLoss;
        break;
    case 0x1919:
    case 0x194a:
        if (owner != side) {
            break;
        }
    case 0x130b:
    case 0x1333:
    case 0x1335:
    case 0x1339:
    case 0x133a:
    case 0x133c:
    case 0x133e:
    case 0x133f:
    case 0x1342:
    case 0x139d:
    case 0x139e:
    case REVIVAL_JAM:
    case 0x14ab:
    case 0x14dd:
    case 0x14e7:
    case 0x14f6:
    case 0x152f:
    case 0x156c:
    case 0x156d:
    case 0x1591:
    case 0x1616:
    case 0x1642:
    case GIGANTES:
    case 0x16c8:
    case 0x17c3:
    case 0x17d6:
    case 0x17e5:
    case 0x17e6:
    case 0x1867:
    case 0x188f:
    case 0x18b7:
    case 0x18c5:
    case 0x18f4:
    case 0x18f7:
    case 0x1939:
    case 0x1950:
    case 0x196a:
    case 0x19c5:
    case 0x1a94:
    case 0x1b18:
    case 0x1b19:
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a:
        result = battleLoss && countsAsDestroyed && toGrave;
        break;
    case SLATE_WARRIOR:
    case ELECTROMAGNETIC_BAGWORM:
    case RIGRAS_LEEVER:
    case APPRENTICE_MAGICIAN:
    case 0x172f:
        result = battleLoss && countsAsDestroyed;
        break;
    case 0x174e:
    case 0x1a07:
        result = battleLoss && countsAsDestroyed && toGrave && BATTLE.revealedId != id;
        break;
    case 0x1914:
        result = countsAsDestroyed && self->faceUp && checkEffects && (!battleLoss ||
                BATTLE.revealedId != id);
        break;
    case 0x16f6:
    case 0x1869:
    case 0x18aa:
    case 0x1951:
        result = checkEffects && countsAsDestroyed && toGrave;
        break;
    case 0x19d2:
        result = !self->faceUp && self->battlePosition && countsAsDestroyed && !battleLoss &&
                toGrave;
        break;
    case 0x1435:
    case 0x1543:
    case 0x1544:
    case 0x1a5d:
        result = !self->faceUp && countsAsDestroyed && toGrave;
        break;
    case 0x1a7d:
        result = !self->faceUp && countsAsDestroyed && toGrave && opposing &&
                !Card_IsMonster(causeId);
        break;
    case 0x18d7:
        if (!self->faceUp && countsAsDestroyed &&
                !((((struct Row *) gOv002_Duel_SlotFlags)[side & 1].cells[departureSlot].value >> 6) & 1)) {
            result = 3;
        }
        break;
    case 0x150d:
        if (f19 && countsAsDestroyed && Ov002_GetEquippedSlot(side, departureSlot) != 0xffff &&
                !((((struct Row *) gOv002_Duel_SlotFlags)[side & 1].cells[departureSlot].value >> 6) & 1)) {
            result = 3;
        }
        break;
    case BLAST_WITH_CHAIN:
        if (f19 && countsAsDestroyed && Ov002_GetEquippedSlot(side, departureSlot) != 0xffff &&
                !(TURN.flags & 1) &&
                !((((struct Row *) gOv002_Duel_SlotFlags)[side & 1].cells[departureSlot].value >> 6) & 1)) {
            result = 3;
        }
        break;
    case 0x16fe:
        result = self->faceUp && !battleLoss && countsAsDestroyed;
        if (result) {
            SlotDepartureEvent next;
            next.raw = (u16)(side ^ opposing) | ((u16)gOv002_Duel_SlotCounter[side & 1].cells[departureSlot].value << 16);
            event = next;
        }
        break;
    case 0x183d:
        result = self->faceUp && checkEffects;
        break;
    case 0x1841:
        if (f21 && toGrave && side == owner && side == (u8)Ov002_GetLinkedBattleSlot(side,
                departureSlot)) {
            result = 1;
        }
        break;
    case FLINT:
        result = f20 && toGrave;
        break;
    case 0x19b0:
        result = f20 && !f21 && f22;
        break;
    case CLOCK_TOWER_PRISON:
        result = countsAsDestroyed && toGrave &&
                gOv002_Duel_SlotCounter[side & 1].cells[departureSlot].value >= 4;
        break;
    case SEISMIC_SHOCKWAVE:
        result = countsAsDestroyed && causeId == id;
        break;
    case 0x1aad:
    case 0x1b2d:
        result = countsAsDestroyed && !battleLoss && opposing && side == owner && toGrave;
        break;
    case 0x164f:
        if (checkEffects && countsAsDestroyed && toGrave) {
            i = self->chain;
            while (i) {
                node = &gOv002_Duel_EffectNodes[i];
                i = node->next;
                if (node->effectId == 0x164f) {
                    Ov002_TryTriggerEffect(PACK(owner, eventType, event.destination, id, 0x400000),
                            (u16)copy, node->value);
                    break;
                }
            }
        }
        break;
    case DIFFERENT_DIMENSION_GATE:
        if (checkEffects && countsAsDestroyed && toGrave) {
            value = 0;
            i = self->chain;
            while (i) {
                node = &gOv002_Duel_EffectNodes[i];
                i = node->next;
                if (node->effectId == DIFFERENT_DIMENSION_GATE) {
                    value = node->value | (value << 16);
                }
            }
            if (value) {
                Ov002_TryTriggerEffect(PACK(owner, eventType, event.destination, id, 0x400000),
                        (u16)copy, value);
            }
        }
        break;
    case 0x13a1:
        if (self->faceUp && event.destination == DECK) {
            Ov002_TryTriggerEffect(PACK(owner, eventType, DECK, id, 0x400000), (u16)copy,
                    event.raw);
        }
        break;
    }
    if (Ov002_SlotHasEffect(side, departureSlot, 0x19ae)) {
        result = 0;
    }
    if (!battleLoss && countsAsDestroyed && toGrave && departureSlot < 5 && Card_IsMonster(id) &&
            Card_IsArchfiend(id)) {
        for (int fieldPlayer = 0; fieldPlayer < 2; fieldPlayer++) {
            if (Ov002_IsCardActiveAt(fieldPlayer, FIELD_SLOT, PANDEMONIUM)) {
                card = SLOT_CARD(fieldPlayer, FIELD_SLOT);
                Ov002_TryTriggerEffect(PACK(fieldPlayer, eventType, FIELD_SLOT, PANDEMONIUM,
                        (((u32)(owner != fieldPlayer) << 24 & 0x1000000))) | 0x200000, TOKEN(card),
                        event.raw);
            }
        }
    }
    if (countsAsDestroyed && toGrave && departureSlot < 5 && Card_IsFusion(id)) {
        if (!battleLoss) {
            for (int fieldPlayer = 0; fieldPlayer < 2; fieldPlayer++) {
                if (Ov002_IsCardActiveAt(fieldPlayer, FIELD_SLOT, 0x187f)) {
                    card = SLOT_CARD(fieldPlayer, FIELD_SLOT);
                    Ov002_TryTriggerEffect(PACK(fieldPlayer, eventType, FIELD_SLOT, 0x187f,
                            (((u32)(owner != fieldPlayer) << 24 & 0x1000000))) | 0x200000,
                            TOKEN(card), event.raw);
                }
            }
        }
        for (j = 0; j < 2; j++) {
            i = TURN.turnPlayer ^ j;
            for (int backSlot = 5; backSlot < 10; backSlot++) {
                if (Ov002_IsCardActiveAt(i, backSlot, 0x1971)) {
                    Ov002_TryTriggerEffect(PACK(i, eventType, backSlot, 0x1971, 0x200000),
                            TOKEN(SLOT_CARD(i, backSlot)), event.raw);
                }
            }
        }
    }
    if (battleLoss && toGrave && Ov002_CountActiveCardsOf(1 - side, 0x18d1, -1)) {
        Ov002_FindNodeWhereFromSlot(self, Ov002_TryTriggerLinkedNitroUnit, &event);
    }
    if (battleLoss && toGrave && Card_IsRoid(id)) {
        for (int monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (Ov002_IsCardActiveAt(side, monsterSlot, 0x1a59)) {
                Ov002_TryTriggerEffect(PACK(side, eventType, monsterSlot, 0x1a59, 0x200000),
                        TOKEN(SLOT_CARD(side, monsterSlot)), event.raw);
            }
        }
    }
    if (battleLoss && toGrave) {
        for (int monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (Ov002_IsCardActiveAt(side, monsterSlot, 0x1a58)) {
                Ov002_TryTriggerEffect(PACK(side, eventType, monsterSlot, 0x1a58, 0x200000),
                        TOKEN(SLOT_CARD(side, monsterSlot)), event.raw);
            }
        }
    }
    if (id == 0x18aa && countsAsDestroyed && Ov002_FindInDeckById(side, 0x1445) >= 0) {
        Ov002_TryTriggerEffect(PACK(side, eventType, 16, 0x1445, 0x400000), 0, event.raw);
    }
    if (Card_GetType(id) == 11 && countsAsDestroyed && toGrave) {
        int pileIndex;
        for (pileIndex = gOv002_Duel_GraveCount[side & 1].count - 1; pileIndex >= 0; pileIndex--) {
            card = &gOv002_Duel.players[side & 1].grave[pileIndex];
            if (card->id == FOREST_GUARD_GREEN_BABOON && !card->used) {
                Ov002_TryTriggerEffect(PACK(side, eventType, GRAVE, FOREST_GUARD_GREEN_BABOON,
                        0x400000), TOKEN(card), event.raw);
            }
        }
        for (pileIndex = gOv002_HandCounts[side & 1].count - 1; pileIndex >= 0; pileIndex--) {
            card = &gOv002_Duel.players[side & 1].hand[pileIndex];
            if (card->id == FOREST_GUARD_GREEN_BABOON) {
                Ov002_TryTriggerEffect(PACK(side, eventType, 16, FOREST_GUARD_GREEN_BABOON,
                        0x400000), TOKEN(card), event.raw);
            }
        }
    }
    if (battleLoss && toGrave && ((self->flags >> 25) & 1) && Ov002_CountSlotEffects(side,
            PLAYER_EFFECTS, 0x197d) == 1) {
        for (int handIndex = gOv002_HandCounts[side & 1].count - 1; handIndex >= 0; handIndex--) {
            card = &gOv002_Duel.players[side & 1].hand[handIndex];
            if (card->id == 0x197d) {
                Ov002_TryTriggerEffect(PACK(side, eventType, 16, 0x197d, 0x400000), TOKEN(card),
                        event.raw);
            }
        }
    }
    if (Card_GetType(id) == 9 && toGrave) {
        for (int monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (Ov002_IsCardActiveAt(owner, monsterSlot, MIRACLE_JURASSIC_EGG)) {
                Ov002_QueueSetSlotFlag(owner, monsterSlot, 5, 1);
            }
        }
    }
    effectAllowed = Ov002_IsCardProhibited(id, copy) == 0;
    if (Ov002_SlotHasEffectValue(TURN.turnPlayer, PLAYER_EFFECTS,
            DIFFUSION_WAVE_MOTION, copy)) {
        effectAllowed = 0;
    }

    switch (id) {
    case 0x14a5:
        if (effectAllowed && toGrave && !self->card.used) {
            Ov002_QueueCardActivation(owner, GRAVE, copy);
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)copy);
        }
        break;
    case HELPOEMER:
        if (!effectAllowed) {
            Ov002_AddPlayerEffect(owner, (u16)id, 5, (u16)copy);
        }
        break;
        /* Token 0x15bd stores the player who takes the damage in the counter word. */
    case 0x15bd:
        if (battleLoss && countsAsDestroyed) {
            Ov002_QueueLoseLifePointsByEffect(self->counter, 500, 1, 0x1595);
        }
        break;
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
        if (countsAsDestroyed) {
            Ov002_QueueLoseLifePointsByEffect(side, 300, 0, 0x166a);
        }
        break;
    case MANTICORE_OF_DARKNESS:
        if (effectAllowed && toGrave) {
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)copy);
        }
        break;
    case TWIN_HEADED_BEHEMOTH:
        if (effectAllowed && checkEffects && countsAsDestroyed && toGrave &&
                !Ov002_CopyHasEffect(copy, self->card.id)) {
            Ov002_AddPlayerEffect(owner, (u16)self->card.id, 1, (u16)copy);
        }
        break;
    case DARK_NECROFEAR:
        if (effectAllowed && side == owner && departureSlot < 5 && countsAsDestroyed && toGrave &&
                opposing) {
            Ov002_AddPlayerEffect(side, (u16)id, 1, (u16)copy);
        }
        break;
    case 0x156b:
        if (!self->faceUp) {
            break;
        }
    case VAMPIRE_LORD:
        if (effectAllowed && side == owner && departureSlot < 5 && !battleLoss && countsAsDestroyed &&
                toGrave && opposing) {
            p = owner == TURN.turnPlayer ? (TURN.phase != 0) * 2 : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)copy);
        }
        break;
    case 0x17de:
        if (effectAllowed && checkEffects && toGrave && Card_GetType(causeId) == 22 &&
                Card_GetIcon(causeId) == 4) {
            p = owner == TURN.turnPlayer ? (TURN.phase != 0) * 2 : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)copy);
        }
        break;
    case SACRED_PHOENIX_OF_NEPHTHYS:
        if (effectAllowed && departureSlot < 5 && !battleLoss && countsAsDestroyed && toGrave) {
            p = owner == TURN.turnPlayer ? (TURN.phase != 0) * 2 : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)copy);
        }
        break;
    case 0x18bc:
        if (effectAllowed && checkEffects && event.destination == REMOVED && self->faceUp &&
                (!battleLoss || BATTLE.revealedId != id)) {
            Ov002_AddPlayerEffect(side, (u16)id, 1, (u16)copy);
        }
        break;
    case HELIOS_DUO_MEGISTUS:
    case HELIOS_TRIS_MEGISTUS:
        if (effectAllowed && battleLoss && countsAsDestroyed && toGrave) {
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)copy);
        }
        break;
    case 0x1a62:
        if (effectAllowed && countsAsDestroyed && toGrave) {
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)((((u8)((owner == TURN.turnPlayer) + 1)) << 4) | 1), (u16)copy);
        }
        break;
    case DESTINY_HERO_FEAR_MONGER:
        if (effectAllowed && battleLoss && countsAsDestroyed && toGrave) {
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)((((u8)((owner == TURN.turnPlayer) + 1)) << 4) | 1), (u16)copy);
        }
        break;
    case 0x1a9f:
        if (owner == side && departureSlot >= 5 && !self->faceUp && opposing && countsAsDestroyed &&
                !battleLoss && toGrave) {
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)copy);
        }
        break;
    }
    if (checkEffects) {
        if (countsAsDestroyed && monsterType == 17 && Ov002_CountFaceUpCardsOf(side, 0x1782)) {
            for (j = 5; j <= 10; j++) {
                if (Ov002_IsCardActiveAt(side, j, MOKEY_MOKEY_SMACKDOWN)) {
                    Ov002_QueueAddSlotEffect(side, j, MOKEY_MOKEY_SMACKDOWN, 2, 0);
                    /* Advance from the player base by one slot to keep the face-up load in this loop. */
                    card = (Ov002CardWord *)& gOv002_Duel.players[side & 1];
                    for (i = 0; i <= 4; card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)),
                            i++) {
                        if (Ov002_GetSlotCardId(side, i) == 0x1782 && HALF((char *)card, 0x38) &&
                                !(TURN.leavingSlots & (1 << (i + (side << 4))))) {
                            Ov002_QueueAddSlotEffect(side, i, (u16)((u8)side | ((u8)j << 8)), 8, 0);
                        }
                    }
                }
            }
        }
        if (countsAsDestroyed && self->faceUp) {
            if (monsterType == 11) {
                Ov002_QueueMarkBothPlayersActiveCardsById(MAJI_GIRE_PANDA);
            }
            if (monsterType == 16) {
                Ov002_QueueMarkPlayerActiveCardsById(side, 0x1875);
            }
        }
        if (monsterType == 1 && (flags & 0x1000)) {
            Ov002_AddPlayerEffect(side, SUPER_REJUVENATION, 2, 0);
        }
    }
    if (battleLoss && toGrave && Card_IsDestinyHero(id)) {
        for (int monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
            if (monsterSlot != departureSlot && Ov002_IsCardActiveAt(side, monsterSlot, 0x1a03)) {
                p = owner == TURN.turnPlayer ? 2 : 1;
                Ov002_QueueAddSlotEffect(side, monsterSlot, 0x1a03, (u16)(((u8)(p & 15) << 4) | 2),
                        (u16)copy);
            }
        }
    }
    if (event.destination == HAND && departureSlot < 5 && !Card_IsToken(id)) {
        Ov002_QueueMarkBothPlayersActiveCardsById(SPRING_OF_REBIRTH);
        if (event.faceUp && Card_IsSpirit(id)) {
            Ov002_QueueMarkBothPlayersActiveCardsById(SPIRIT_S_INVITATION);
        }
        Ov002_AddCountersToActiveCards(0x18b2, 1 << (owner * 8));
    }

    switch (result) {
    case 1:
        Ov002_TryTriggerEffect(PACK(owner, eventType, event.destination, id, 0x400000), (u16)copy,
                event.raw);
        return;
    case 2:
        return;
    case 3:
        Ov002_TryTriggerEffect(PACK(side, eventType, departureSlot, id, 0x200000), (u16)copy,
                event.raw);
        return;
    }
}

