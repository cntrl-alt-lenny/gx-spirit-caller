#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "game/ov002_core.h"

#include "../game/ov002_turn.h"

#define PLAYER(x) (*(Ov002Player *)((char *)&gOv002_Duel + ((x) & 1) * (int)sizeof(Ov002Player)))
#define W(p) (*(int *)(p))
#define U(p) (*(u32 *)(p))
#define H(p) (*(u16 *)(p))
extern char gOv002_HandCounts[], gOv002_Duel_RemovedCounts[];
extern char gOv002_Duel_SlotActive[], gOv002_SlotEffectChains[], gOv002_Duel_SlotCounter[], gOv002_Duel_SlotFlags[];
extern Ov002Node gOv002_Duel_EffectNodes[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);
extern void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int type);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_CountOccupiedAttachments(int player, int targetSlot);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_CountMonstersIncludingBattle(int player);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
extern int Ov002_CountFaceUpTraps(int player);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_CountFaceUpMonstersOfAttributeExcept(int player, int attribute, int exceptSlot);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_CountInGraveWhere(int player, int (*test)(int id));
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountTrapsInGraveByIcon(int player, int icon);
extern int Ov002_CountTokensOnField(u32 side);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern u32 Ov002_GetSlotAttributeMask(int player, int slot);
extern int Ov002_CountRemovedMonstersExceptValue80(int player);
extern int Card_IsDestinyHero(int id);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern u32 Ov002_GetStatChangesFromSlots0To9(Ov002CardStats *stats, int sourcePlayer,
        int sourceSlot, int player, int slot);
extern int Card_IsInCard6826Group(int card);
extern int Ov002_CountUnusedInGrave(int side, u32 id);
extern int Card_IsPhantomBeast(int card);
extern u32 Ov002_GetFieldSpellStatChanges(Ov002CardStats *card, int side, int index, int other,
        int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern u32 Card_GetIcon(int id);
extern u32 Card_GetType(int id);
extern int Ov002_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);
extern int Ov002_GetSlotTypeExceptSerial(int player, int slot, int exclude);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Card_IsAmazoness(int id), Card_IsElementalHero(int id), Card_IsGadget(int id);

void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats) {
    int equipAttack, equipDefense, attack, auraAttack;
    int defense, auraDefense, fieldAttack, fieldDefense, reverse, locked;
    int attributeSerial, active, i, j, link;
    char *flags, *presence;
    Ov002CardStats copiedStats;
    int countMatches;
    Ov002Node *node;
    int kind, sourceSlot, value, slotOffset;
    u32 otherPlayer;

    stats->kind = 0;
    stats->attribute = 0;
    stats->level = 0;
    stats->baseAttack = 0;
    stats->attack = 0;
    stats->baseDefense = 0;
    stats->defense = 0;
    stats->mask24 = 0;
    equipAttack = 0;
    equipDefense = 0;
    attack = 0;
    defense = 0;
    auraAttack = 0;
    auraDefense = 0;
    locked = 0;
    stats->mask28 = 0;
    stats->id = Ov002_GetSlotCardId(player, slot);
    if (stats->id == 0) {
        return;
    }
    if (slot >= 5) {
        return;
    }
    stats->kind = Ov002_GetSlotType(player, slot);
    stats->attribute = Ov002_GetSlotAttributeWithPriority(player, slot, &attributeSerial);
    stats->level = Ov002_GetSlotLevel(player, slot);
    stats->flags = 1 << stats->attribute;
    slotOffset = slot * (int)sizeof(Ov002Slot);
#define playerOffset ((player & 1) * (int)sizeof(Ov002Player))
    flags = gOv002_Duel_SlotFlags + playerOffset;
    presence = gOv002_Duel_SlotActive + playerOffset;
    active = H(presence + slotOffset) & ~((U(flags + slotOffset) >> 6) & 1) & ~(((U(flags +
            slotOffset) >> 1) | (U(flags + slotOffset) >> 2)) & 1);
    if (attributeSerial == 0 && (stats->id == 0x18c7 || stats->id == ELEMENTAL_HERO_ERIKSHIELER) &&
            active) {
        stats->flags |= 0x78;
    }
    Ov002_ComputeBaseCardStats(player, slot, stats);
    stats->attack = stats->baseAttack;
    stats->defense = stats->baseDefense;
    if (H(presence + slotOffset) == 0) {
        return;
    }
    stats->mask24 = Ov002_GetSpellImmunityMask(player, slot);
    stats->mask28 = Ov002_GetTrapImmunityMask(player, slot);
    reverse = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x1257);
    if (active) {
        switch (stats->id) {
        case 0xfb2:
            attack += Ov002_CountFaceUpCardsOf(player, 0x11d0) * 500;
            break;
        case PUMPKING_THE_KING_OF_GHOSTS:
            if ((U(flags + slotOffset) >> 5) & 1) {
                attack += 100;
                defense += 100;
            }
            break;
        case 0x1116:
            attack += Ov002_CountMonstersInGrave(player) * 100;
            break;
        case 0x1091:
            attack += Ov002_CountFaceUpMonstersOfType(0, 13) * 100;
            attack += Ov002_CountFaceUpMonstersOfType(1, 13) * 100;
            break;
        case 0x1128:
            {
                int n = Ov002_CountFaceUpCards(HARPIE_LADY) * 300;
                attack += n;
                defense += n;
            }
            break;
        case 0x113d:
            attack += Ov002_CountFaceUpMonstersOfType(0, 7) * 100;
            attack += Ov002_CountFaceUpMonstersOfType(1, 7) * 100;
            break;
        case 0x1193:
            attack += Ov002_CountOccupiedAttachments(player, slot) * 500;
            break;
        case 0x11aa:
            {
                int n = W(gOv002_HandCounts + playerOffset) * 300;
                attack += n;
                defense += n;
            }
            break;
        case 0x11d0:
            attack += Ov002_CountFaceUpCardsOf(player, 0xfb2) * 500;
            break;
        case 0x129e:
        case 0x154a:
            {
                for (link = 0; link < 2; link++) {
                    int id;
                    for (i = 0; i < PLAYER(link).graveCount; i++) {
                        id = PLAYER(link).grave[i].id;
                        if (id == 0xfc9 || id == 0x1278 || id == 0x142d) {
                            attack += 300;
                        }
                    }
                }
            }
            break;
        case INSECT_QUEEN:
            attack += Ov002_CountFaceUpMonstersOfType(0, 10) * 200;
            attack += Ov002_CountFaceUpMonstersOfType(1, 10) * 200;
            break;
        case COPYCAT:
            stats->attack = (u16)U(gOv002_Duel_SlotCounter + playerOffset + slotOffset);
            stats->defense = (u16)(U(gOv002_Duel_SlotCounter + playerOffset + slotOffset) >> 16);
            break;
        case 0x1377:
            {
                int other = 1 - player;
                attack += Ov002_CountInGraveByType(other, 1) * 500;
                attack += Ov002_CountFaceUpMonstersOfType(other, 1) * 500;
            }
            break;
        case DARK_PALADIN:
            for (j = 0; j < 2; j++) {
                attack += Ov002_CountInGraveByType(j, 1) * 500;
                attack += Ov002_CountFaceUpMonstersOfType(j, 1) * 500;
            }
            break;
        case 0x1336:
            {
                int n = W(gOv002_HandCounts + playerOffset) * 400;
                attack -= n;
                defense -= n;
            }
            break;
        case 0x133d:
            if (Ov002_CountMonstersIncludingBattle(1 - player) > 0) {
                attack -= 1000;
            }
            break;
        case SLIFER_THE_SKY_DRAGON:
            {
                int n = W(gOv002_HandCounts + playerOffset) * 1000;
                stats->defense = n;
                stats->attack = n;
            }
            break;
        case THE_WINGED_DRAGON_OF_RA:
            if ((U(flags + slotOffset) >> 4) & 1) {
                int n = W(gOv002_Duel_SlotCounter + playerOffset + slotOffset);
                attack += n;
                defense += n;
            } else {
                stats->attack = (u16)U(gOv002_Duel_SlotCounter + playerOffset + slotOffset);
                stats->defense = (u16)(U(gOv002_Duel_SlotCounter + playerOffset +
                        slotOffset) >> 16);
            }
            break;
        case 0x13a9:
            if (Ov002_CountFaceUpMonstersOfTypeExcept(player, 10, slot) == 0) {
                stats->attack = 1000;
                stats->defense = 1000;
            }
            break;
        case SLATE_WARRIOR:
            if ((U(flags + slotOffset) >> 5) & 1) {
                attack += 500;
                defense += 500;
            }
            break;
        case NUVIA_THE_WICKED:
            attack -= Ov002_CountMonstersIncludingBattle(1 - player) * 200;
            break;
        case 0x1437:
            if (Ov002_CountFaceUpTraps(0) != 0 || Ov002_CountFaceUpTraps(1) != 0) {
                stats->attack = 3000;
                stats->defense = 3000;
            }
            break;
        case 0x1484:
            if (player == TURN.turnPlayer && TURN.phase == 3) {
                attack += 300;
            }
            break;
        case 0x1486:
            if (player != TURN.turnPlayer && TURN.phase == 3) {
                attack += 300;
            }
            break;
        case 0x14ec:
            attack += Ov002_CountInGraveByType(player, 17) * 200;
            break;
        case GRADIUS_OPTION:
            {
                int n = Ov002_GetEquippedSlot(player, slot);
                if (n != 0xffff) {
                    Ov002_ComputeCardStats((u8)n, (u8)((u16)n >> 8), &copiedStats);
                    stats->attack = copiedStats.attack;
                    locked = 1;
                    stats->defense = copiedStats.defense;
                }
            }
            break;
        case 0x1570:
            if (U(gOv002_HandCounts + playerOffset) <= 1) {
                attack += 400;
            }
            break;
        case 0x157d:
            attack += Ov002_CountFaceUpMonstersOfTypeExcept(player, 1, slot) * 500;
            break;
        case 0x160d:
            attack += Ov002_CountFaceUpMonstersWhere(player, Card_IsAmazoness) * 100;
            break;
        case AMAZONESS_TIGER:
            attack += Ov002_CountFaceUpMonstersWhere(player, Card_IsAmazoness) * 400;
            break;
        case 0x1615:
            attack += Ov002_GetSlotSpellCounterCount(player, slot) * 200;
            break;
        case BREAKER_THE_MAGICAL_WARRIOR:
            attack += Ov002_GetSlotSpellCounterCount(player, slot) * 300;
            break;
        case 0x1651:
            attack += Ov002_CountMonstersIncludingBattle(1 - player) * 500;
            break;
        case 0x1654:
        case 0x1688:
            stats->attack = W(gOv002_Duel_SlotCounter + playerOffset + slotOffset);
            break;
        case 0x16ac:
            attack += Ov002_CountFaceUpMonstersOfTypeExcept(player, 7, slot) * 500;
            attack += Ov002_CountFaceUpMonstersOfType(1 - player, 7) * 500;
            break;
        case 0x16c3:
            stats->attack = Ov002_CountMonstersInGrave(player) * 300;
            break;
        case 0x16ca:
            stats->attack = W(gOv002_Duel_RemovedCounts + playerOffset) * 400;
            stats->defense = W(gOv002_Duel_RemovedCounts + playerOffset) * 400;
            break;
        case 0x1742:
            {
                if (((Ov002Player *)((char *)&gOv002_Duel + playerOffset))->slots[FIELD_SLOT].card.id == 0x175e) {
                    int n = PLAYER(player).lifePoints - PLAYER(1 - player).lifePoints;
                    if (n < 0) {
                        n = 0;
                    }
                    attack += n;
                    defense += n;
                }
            }
            break;
        case 0x1755:
            {
                stats->attack = Ov002_CountFaceUpMonstersOfType(1 - player, 3) * 1000 +
                        Ov002_CountFaceUpMonstersOfTypeExcept(player, 3, slot) * 1000;
                stats->defense = stats->attack;
            }
            break;
        case 0x1789:
            if (W(gOv002_HandCounts + playerOffset) == 0 &&
                    Ov002_CountSpellsAndTrapsWithFilters(player, 0, 0, 0) == 0) {
                attack += 1500;
            }
            break;
        case 0x17e1:
            {
                attack += Ov002_CountFaceUpMonstersOfAttribute(1 - player, 4) * 1000 +
                        Ov002_CountFaceUpMonstersOfAttributeExcept(player, 4, slot) * 1000;
            }
            break;
        case ELEMENT_DRAGON:
        case 0x1827:
        case 0x1860:
            if (Ov002_CountFaceUpMonstersOfAttribute(player, 4) != 0 ||
                    Ov002_CountFaceUpMonstersOfAttribute(1 - player, 4) != 0) {
                attack += 500;
            }
            break;
        case 0x17eb:
            {
                int n = W(gOv002_HandCounts + playerOffset) * 400;
                attack += n;
                defense += n;
            }
            break;
        case STRONGHOLD_THE_MOVING_FORTRESS:
            if (Ov002_IsTrapMonster(player, slot) != 0 && Ov002_CountFaceUpCardsOf(player,
                    GREEN_GADGET) != 0 && Ov002_CountFaceUpCardsOf(player, RED_GADGET) != 0 &&
                    Ov002_CountFaceUpCardsOf(player, YELLOW_GADGET) != 0) {
                stats->attack = 3000;
            }
            break;
        case SILENT_MAGICIAN_LV4:
            attack += Ov002_GetSlotSpellCounterCount(player, slot) * 500;
            break;
        case BLUE_EYES_SHINING_DRAGON:
        case RED_EYES_DARKNESS_DRAGON:
            attack += Ov002_CountInGraveByType(player, 1) * 300;
            break;
        case 0x18c3:
            {
                int counts[2] = { 0, 0 };
                for (i = 0; i <= 4; i++) {
                    if (Ov002_GetSlotCardId(player, i) == 0x18c3 &&
                            ((Ov002Player *)((char *)&gOv002_Duel + playerOffset))->slots[i].faceUp != 0) {
                        counts[((Ov002Player *)((char *)&gOv002_Duel + playerOffset))->slots[i].battlePosition]++;
                    }
                }
                if (counts[1] == 0) {
                    attack += counts[0] * 1000;
                }
                if (counts[0] == 0) {
                    defense += counts[1] * 1000;
                }
            }
            break;
        case 0x190f:
            if (W(gOv002_HandCounts + playerOffset) == 0) {
                attack += 1000;
            }
            break;
        case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
        case 0x1a00:
            attack += Ov002_CountInGraveWhere(player, Card_IsElementalHero) * 300;
            break;
        case 0x194c:
            attack += Ov002_CountMonsters(1 - player) * 200;
            attack -= (Ov002_CountMonsters(player) - 1) * 500;
            break;
        case 0x1983:
            attack += Ov002_GetSlotSpellCounterCount(player, slot) * 500;
            break;
        case URIA_LORD_OF_SEARING_FLAMES:
            attack += Ov002_CountTrapsInGraveByIcon(player, 4) * 1000;
            break;
        case 0x19be:
            {
                int n = Ov002_CountFaceUpMonstersOfType(1 - player, 7);
                int m = Ov002_CountFaceUpMonstersOfTypeExcept(player, 7, slot);
                attack = (m + n) * 100;
                defense = attack;
            }
            break;
        case 0x19c4:
            {
                int n = Ov002_CountTokensOnField(1);
                int m = Ov002_CountTokensOnField(0);
                stats->defense = (m + n) * 500;
                stats->attack = stats->defense;
            }
            break;
        case 0x19cc:
            attack += Ov002_CountInGrave(player, 0x1919) * 300;
            break;
        case 0x19d1:
            attack += Ov002_CountInGrave(player, stats->id) * 500;
            break;
        case 0x19d3:
            if (W(gOv002_Duel_SlotCounter + playerOffset + slotOffset) & 1) {
                attack += 1000;
            }
            break;
        case 0x19d6:
            attack += Ov002_CountInGrave(player, TREEBORN_FROG) * 500;
            break;
        case ELEMENTAL_HERO_ERIKSHIELER:
            {
                otherPlayer = 1 - player;
                countMatches = 0;
                for (i = 0; i <= 4; i++) {
                    if (PLAYER(otherPlayer).slots[i].card.id != 0 &&
                            PLAYER(otherPlayer).slots[i].faceUp != 0) {
                        u32 mask = Ov002_GetSlotAttributeMask(otherPlayer, i);
                        if (stats->flags & mask) {
                            countMatches++;
                        }
                    }
                }
                attack += countMatches * 300;
            }
            break;
        case 0x19f5:
            attack = W(gOv002_Duel_RemovedCounts + playerOffset) * 300;
            defense = attack;
            break;
        case 0x19f6:
            {
                int n = Ov002_CountRemovedMonstersExceptValue80(1);
                int m = Ov002_CountRemovedMonstersExceptValue80(0);
                stats->defense = (m + n) * 100;
                stats->attack = stats->defense;
            }
            break;
        case HELIOS_DUO_MEGISTUS:
            {
                int n = Ov002_CountRemovedMonstersExceptValue80(1);
                int m = Ov002_CountRemovedMonstersExceptValue80(0);
                stats->defense = (m + n) * 200;
                stats->attack = stats->defense;
            }
            break;
        case HELIOS_TRIS_MEGISTUS:
            {
                int n = Ov002_CountRemovedMonstersExceptValue80(1);
                int m = Ov002_CountRemovedMonstersExceptValue80(0);
                stats->defense = (m + n) * 300;
                stats->attack = stats->defense;
            }
            break;
        case DESTINY_HERO_DREADMASTER:
            {
                stats->attack = 0;
                for (i = 0; i <= 4; i++) {
                    if (i != slot && ((Ov002Player *)((char *)&gOv002_Duel + playerOffset))->slots[i].card.id != 0 &&
                            ((Ov002Player *)((char *)&gOv002_Duel + playerOffset))->slots[i].faceUp != 0 &&
                            Card_IsDestinyHero(Ov002_GetSlotCardId(player, i)) != 0) {
                        stats->attack += Ov002_GetSlotBaseAttack(player, i);
                    }
                }
                stats->defense = stats->attack;
            }
            break;
        case 0x1a6f:
            {
                int n = Ov002_CountSpellsAndTraps(0);
                int m = Ov002_CountSpellsAndTraps(1);
                attack = (n + m) * 400;
            }
            break;
        case 0x1a75:
            attack = Ov002_CountSpellsAndTraps(1 - player) * 400;
            break;
        case CYBERDARK_DRAGON:
            attack = Ov002_CountMonstersInGrave(player) * 100;
            break;
        case 0x1b16:
            if (Ov002_CountFaceUpMonstersWhere(player, Card_IsGadget) != 0) {
                attack = 2000;
            }
            break;
        case 0x1b4d:
            {
                int a = PLAYER(player).lifePoints;
                int b = PLAYER(1 - player).lifePoints;
                if (b > a) {
                    attack = b - a;
                }
            }
            break;
        case 0x1b7e:
            attack = Ov002_CountFaceUpMonstersOfAttribute(player, 6) * 500;
            break;
        }
    }

    switch (stats->id) {
    case 0x1782:
        if ((stats->mask24 & 1) <= 0) {
            for (i = 5; i <= 10; i++) {
                if (Ov002_IsCardActiveAt(player, i, MOKEY_MOKEY_SMACKDOWN) != 0 &&
                        Ov002_SlotHasEffect(player, i, MOKEY_MOKEY_SMACKDOWN) != 0) {
                    stats->attack = 3000;
                }
            }
        }
        break;
    case 0x19ed:
        locked = 1;
        break;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            if (PLAYER(i).slots[j].card.id != 0) {
                u32 f = PLAYER(i).slots[j].flags;
                int enabled = PLAYER(i).slots[j].faceUp;
                enabled &= ~((f >> 6) & 1);
                if (enabled & ~(((f >> 1) | (f >> 2)) & 1)) {
                    u32 n = Ov002_GetStatChangesFromSlots0To9(stats, i, j, player, slot);
                    auraAttack += (short) (u16)n;
                    auraDefense += (short) (u16)(n >> 16);
                }
            }
        }
    }
    if (Card_IsInCard6826Group(stats->id) != 0) {
        auraAttack += Ov002_CountUnusedInGrave(player, 0x1aaa) * 300;
    }
    if (Card_IsPhantomBeast(stats->id) != 0) {
        auraAttack += Ov002_CountUnusedInGrave(0, 0x1b2a) * 300;
        auraAttack += Ov002_CountUnusedInGrave(1, 0x1b2a) * 300;
    }
    fieldDefense = 0;
    fieldAttack = 0;
    for (i = 0; i < 2; i++) {
        if (PLAYER(i).slots[FIELD_SLOT].card.id != 0) {
            u32 f = PLAYER(i).slots[FIELD_SLOT].flags;
            int enabled = PLAYER(i).slots[FIELD_SLOT].faceUp;
            enabled &= ~((f >> 6) & 1);
            if ((enabled & ~(((f >> 1) | (f >> 2)) & 1)) && (stats->mask24 & ((player != i) +
                    1)) <= 0) {
                u32 n = Ov002_GetFieldSpellStatChanges(stats, i, FIELD_SLOT, player, slot);
                fieldAttack += (short) (u16)n;
                fieldDefense += (short) (u16)(n >> 16);
                if (Ov002_GetSlotLinkKind(player, slot, i, FIELD_SLOT) == 0) {
                    auraAttack += fieldAttack;
                    auraDefense += fieldDefense;
                    fieldDefense = 0;
                    fieldAttack = 0;
                }
            }
        }
    }
    link = H(gOv002_SlotEffectChains + playerOffset + slotOffset);
    while (link != 0) {
        node = &gOv002_Duel_EffectNodes[link];
        u16 code = node->pair;
        kind = node->kind;
        value = node->value;
        int side = (unsigned char)code;
        sourceSlot = (unsigned char)(code >> 8);
        link = node->next;
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            switch (code) {
            case 0x1482:
            case DEAL_OF_PHANTOM:
            case 0x1520:
            case 0x16c4:
            case WILD_NATURE_S_RELEASE:
            case 0x1737:
            case 0x17bc:
            case 0x1835:
            case THE_BIG_MARCH_OF_ANIMALS:
            case 0x18ca:
            case OJAMUSCLE:
            case WHITE_HORNS_D:
            case RAVIEL_LORD_OF_PHANTASMS:
            case 0x1a7a:
                attack += node->value;
                break;
            case 0x1a1c:
            case 0x1a32:
                attack += 400;
                break;
            case REINFORCEMENTS:
            case LUMINOUS_SOLDIER:
            case MYSTICAL_BEAST_SERKET:
            case EXODIA_NECROSS:
            case 0x1704:
            case MAJI_GIRE_PANDA:
            case 0x1875:
            case 0x188f:
            case 0x18ae:
            case 0x1941:
            case ETOILE_CYBER:
            case 0x1a0f:
            case 0x1aef:
                attack += 500;
                break;
            case 0x10ac:
            case RUSH_RECKLESSLY:
            case 0x154d:
            case 0x172b:
                attack += 700;
                break;
            case ROPE_OF_LIFE:
            case 0x1a60:
                attack += 800;
                break;
            case 0x1184:
            case SATELLITE_CANNON:
            case 0x1507:
            case 0x1508:
            case 0x164d:
            case 0x1690:
            case 0x17ed:
            case RAGING_FLAME_SPRITE:
            case 0x1a1d:
            case DESTINY_HERO_DASHER:
                attack += 1000;
                break;
            case 0x17c9:
                attack += 3000;
                break;
            case MASK_OF_WEAKNESS:
            case 0x1446:
            case AMAZONESS_ARCHERS:
            case 0x19b4:
                attack -= value;
                break;
            case ZOMBYRA_THE_DARK:
                attack -= 200;
                break;
            case ROCKET_WARRIOR:
            case 0x160e:
            case 0x1644:
                attack -= 500;
                break;
            case CASTLE_WALLS:
                defense += 500;
                break;
            case THE_RELIABLE_GUARDIAN:
                defense += 700;
                break;
            case SNAKE_FANG:
                defense -= 500;
                break;
            case GRACEFUL_DICE:
            case ENERGY_DRAIN:
                attack += value;
                defense += value;
                break;
            case PUMPKING_THE_KING_OF_GHOSTS:
                attack += 100;
                defense += 100;
                break;
            case 0x1527:
            case HELIOS_DUO_MEGISTUS:
                attack += 300;
                defense += 300;
                break;
            case HELIOS_TRIS_MEGISTUS:
                attack += 500;
                defense += 500;
                break;
            case 0x14b9:
                attack += 700;
                defense += 700;
                break;
            case 0x14d7:
                attack += 1000;
                defense += 1000;
                break;
            case SKULL_DICE:
            case BARK_OF_DARK_RULER:
                attack -= value;
                defense -= value;
                break;
            case CURSE_OF_AGING:
                attack -= 500;
                defense -= 500;
                break;
            case UNITY:
            case MICRO_RAY:
            case 0x1863:
                stats->defense = value;
                defense = equipDefense = auraDefense = 0;
                break;
            case 0x1819:
                if (value != 0) {
                    stats->attack = 3000;
                    attack = 0;
                }
                break;
            case 0x1840:
                stats->attack = 2700;
                attack = 0;
                break;
            case 0x190e:
                stats->attack = 2000;
                attack = equipAttack = auraAttack = 0;
                break;
            case 0x1aca:
                stats->attack = value;
                attack = 0;
                {
                    Ov002Node *next = &gOv002_Duel_EffectNodes[node->next];
                    stats->defense = next->value;
                    link = next->next;
                }
                break;
            case DARK_ARTIST:
                if (!locked) {
                    stats->defense = (stats->defense + defense + equipDefense + auraDefense +
                            1) >> 1;
                    defense = equipDefense = auraDefense = 0;
                }
                break;
            case 0x1153:
                if (!locked) {
                    if (value) {
                        stats->attack = (stats->attack + attack + equipAttack + auraAttack) * 2;
                    } else {
                        stats->attack = (stats->attack + attack + equipAttack + auraAttack +
                                1) >> 1;
                    }
                    attack = equipAttack = auraAttack = 0;
                }
                break;
            case 0x1337:
                if (!locked) {
                    stats->attack = stats->baseAttack * 2;
                }
                break;
            case RIRYOKU:
                {
                    int n = (value / 2) * 10;
                    if (value & 1) {
                        attack += n;
                    } else if (!locked) {
                        stats->attack = n;
                        attack = equipAttack = auraAttack = 0;
                    }
                }
                break;
            case LIMITER_REMOVAL:
            case 0x1445:
                if (!locked) {
                    int n = value * 10;
                    stats->attack = n;
                    attack = equipAttack = auraAttack = 0;
                }
                break;
            case SHRINK:
                if (!locked) {
                    stats->attack = (stats->baseAttack + 1) >> 1;
                }
                break;
            case ADHESION_TRAP_HOLE:
                if (!locked) {
                    stats->attack = (stats->baseAttack + 1) >> 1;
                }
                break;
            case 0x19ab:
            case CELESTIAL_TRANSFORMATION:
                if (!locked) {
                    stats->attack = value;
                    attack = equipAttack = auraAttack = 0;
                }
                break;
            case SLATE_WARRIOR:
            case ELECTROMAGNETIC_BAGWORM:
            case RIGRAS_LEEVER:
                if (kind == 3) {
                    attack -= 500;
                    defense -= 500;
                }
                break;
            case MUCUS_YOLK:
                if (kind == 3) {
                    attack += 1000;
                }
                break;
            case PYRAMID_ENERGY:
                switch (value) {
                case 1:
                    attack += 200;
                    break;
                case 2:
                    defense += 500;
                    break;
                }
                break;
            case 0x17ab:
                stats->attack += reverse ? -1000 : 1000;
                stats->defense += reverse ? -1000 : 1000;
                break;
            case 0x17ac:
                stats->attack += reverse ? -2000 : 2000;
                stats->defense += reverse ? -2000 : 2000;
                break;
            case 0x1890:
                if (value != 1 && TURN.phase == 3) {
                    attack += value;
                }
                break;
            case STEAMROID:
                attack += (short) value;
                break;
            case POWER_BOND:
                if ((stats->mask24 & 1) <= 0) {
                    attack += stats->baseAttack;
                }
                break;
            case 0x154c:
                attack -= 400;
                break;
            case DARK_JEROID:
                attack -= 800;
                break;
            case 0x17b3:
                stats->defense = 0;
                break;
            case RISING_ENERGY:
                attack += 1500;
                break;
            }
            break;
        case 5:
            if (code == TWIN_HEADED_BEHEMOTH) {
                stats->attack = 1000;
                stats->defense = 1000;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            {
                if (PLAYER(side).slots[sourceSlot].card.id != 0 &&
                        !((PLAYER(side).slots[sourceSlot].flags >> 6) & 1)) {
                    switch (Ov002_GetSlotCardId(side, sourceSlot)) {
                    case CASTLE_OF_DARK_ILLUSIONS:
                        if (stats->kind == 2) {
                            auraAttack += 200;
                            auraDefense += 200;
                        }
                        break;
                    case SHADOW_SPELL:
                        if ((stats->mask28 & 2) <= 0) {
                            auraAttack -= 700;
                        }
                        break;
                    case FAIRY_BOX:
                        if ((stats->mask28 & 2) <= 0) {
                            stats->attack = 0;
                            attack = equipAttack = auraAttack = 0;
                        }
                        break;
                    case WEAPON_CHANGE:
                        if (!locked && (stats->mask24 & 1) <= 0) {
                            Ov002Node *a = &gOv002_Duel_EffectNodes[node->next];
                            Ov002Node *b = &gOv002_Duel_EffectNodes[a->next];
                            if (a->pair == WEAPON_CHANGE && b->pair == WEAPON_CHANGE) {
                                stats->attack = a->value;
                                attack = equipAttack = auraAttack = 0;
                                stats->defense = b->value;
                                defense = equipDefense = auraDefense = 0;
                            }
                        }
                        break;
                    case SHATTERED_AXE:
                        if ((stats->mask28 & ((player != side) + 1)) <= 0) {
                            auraAttack -= Ov002_GetSlotCounterBelowLimit(side, sourceSlot) * 500;
                        }
                        break;
                    case MOKEY_MOKEY_SMACKDOWN:
                        if (player == side && (stats->mask24 & ((player != side) + 1)) <= 0) {
                            stats->attack = 3000;
                            attack = 0;
                        }
                        break;
                    case RARE_METALMORPH:
                        if ((stats->mask28 & ((player != side) + 1)) <= 0) {
                            auraAttack += 500;
                        }
                        break;
                    case IMPENETRABLE_FORMATION:
                        if ((stats->mask24 & 1) <= 0) {
                            int i, count = 0;
                            int all = 1;
                            for (i = 0; i <= 4; i++) {
                                if (PLAYER(side).slots[i].card.id != 0) {
                                    count++;
                                    if (PLAYER(side).slots[i].battlePosition == 0) {
                                        all = 0;
                                    }
                                }
                            }
                            if (count >= 2 && all) {
                                auraDefense += 700;
                            }
                        }
                        break;
                    case COMMON_SOUL:
                        if ((stats->mask24 & ((player != side) + 1)) <= 0 && node->parameter != 0) {
                            auraAttack += value;
                        }
                        break;
                    }
                    if (Card_GetIcon(PLAYER(side).slots[sourceSlot].card.id) == 2) {
                        auraAttack += fieldAttack;
                        auraDefense += fieldDefense;
                        fieldAttack = fieldDefense = 0;
                    }
                }
            }
            break;
        case 10:
        case 11:
            {
                int id = PLAYER(side).slots[sourceSlot].card.id;
                if (id != 0 && PLAYER(side).slots[sourceSlot].faceUp != 0 &&
                        !((PLAYER(side).slots[sourceSlot].flags >> 6) & 1)) {
                    switch (Card_GetType(id)) {
                    case 23:
                        if ((stats->mask28 & ((player != side) + 1)) <= 0) {
                            break;
                        }
                        continue;
                    default:
                        if ((stats->mask24 & ((player != side) + 1)) <= 0) {
                            break;
                        }
                        continue;
                    }
                    switch (id) {
                    case 0x1496:
                    case 0x165c:
                    case 0x193a:
                        equipAttack += 300;
                        break;
                    case 0x10dd:
                    case 0x10e3:
                    case KUNAI_WITH_CHAIN:
                    case CESTUS_OF_DAGLA:
                    case BLAST_WITH_CHAIN:
                    case 0x165e:
                    case 0x165f:
                    case 0x19b0:
                    case D_CHAIN:
                        equipAttack += 500;
                        break;
                    case 0x10d8:
                    case 0x10e7:
                    case 0x1234:
                    case 0x1242:
                    case SWORD_OF_DRAGONS_SOUL:
                    case 0x1467:
                    case 0x16cc:
                        equipAttack += 700;
                        break;
                    case 0x13f6:
                    case 0x150c:
                    case 0x1989:
                    case 0x19d8:
                        equipAttack += 800;
                        break;
                    case AXE_OF_DESPAIR:
                        equipAttack += 1000;
                        break;
                    case 0x143c:
                        equipAttack += PLAYER(side).slots[sourceSlot].counter;
                        break;
                    case 0x10df:
                        equipDefense += 800;
                        break;
                    case 0x10d3:
                    case 0x10d5:
                    case 0x10d7:
                    case 0x10da:
                    case 0x10dc:
                    case 0x10de:
                    case 0x10e1:
                    case 0x10e2:
                    case 0x10e5:
                    case 0x10e8:
                    case 0x10e9:
                    case 0x10eb:
                    case 0x10ec:
                    case 0x10ed:
                    case 0x10ee:
                    case METALMORPH:
                        equipAttack += 300;
                        equipDefense += 300;
                        break;
                    case 0x10e0:
                        equipAttack += 700;
                        equipDefense += 700;
                        break;
                    case 0x17fa:
                    case 0x17fb:
                        equipAttack += 1500;
                        equipDefense += 1500;
                        break;
                    case 0x13e3:
                    case 0x1661:
                        equipAttack -= 500;
                        break;
                    case 0x10d4:
                    case 0x10d9:
                    case 0x10db:
                    case 0x10ea:
                    case 0x12ee:
                    case 0x12ef:
                        equipAttack += 400;
                        equipDefense -= 200;
                        break;
                    case MASK_OF_BRUTALITY:
                        equipAttack += 1000;
                        equipDefense -= 1000;
                        break;
                    case 0x1237:
                        if (!locked) {
                            if (PLAYER(side).lifePoints < PLAYER(1 - side).lifePoints) {
                                stats->attack = stats->baseAttack * 2;
                            }
                            if (PLAYER(side).lifePoints > PLAYER(1 - side).lifePoints) {
                                stats->attack = (stats->baseAttack + 1) >> 1;
                            }
                        }
                        break;
                    case 0x12c6:
                        if (stats->kind == 7) {
                            switch (PLAYER(side).slots[sourceSlot].counter) {
                            case 1:
                                equipAttack += 700;
                                break;
                            case 2:
                                equipDefense += 700;
                                break;
                            }
                        }
                        break;
                    case GERM_INFECTION:
                        if (stats->kind != 7) {
                            equipAttack -= Ov002_GetSlotCounterBelowLimit(side, sourceSlot) * 300;
                        }
                        break;
                    case STIM_PACK:
                        equipAttack += 700 - Ov002_GetSlotCounterBelowLimit(side, sourceSlot) * 200;
                        break;
                    case 0x145c:
                        equipAttack += Ov002_CountMonstersWithFilters(side, 1, 0) * 800;
                        equipDefense += Ov002_CountMonstersWithFilters(side, 1, 0) * 800;
                        break;
                    case 0x145d:
                        equipAttack += Ov002_CountSpellsAndTraps(side) * 500;
                        equipDefense += Ov002_CountSpellsAndTraps(side) * 500;
                        break;
                    case 0x149f:
                        if (Ov002_GetSlotTypeExceptSerial(player, slot,
                                PLAYER(side).slots[sourceSlot].serial) == 15) {
                            equipAttack += 500;
                            equipDefense += 500;
                        }
                        break;
                    case 0x17a0:
                        equipAttack += PLAYER(side).slots[sourceSlot].counter * 1000;
                        break;
                    case 0x1959:
                        equipAttack += Ov002_CountOtherFaceUpMonstersWithSameId(player, slot) * 800;
                        break;
                    case 0x15b0:
                    case 0x15ce:
                    case 0x194b:
                        if (kind == 11) {
                            equipAttack += 400;
                            equipDefense += 400;
                        }
                        break;
                    case Z_METAL_TANK:
                        if (kind == 11) {
                            equipAttack += 600;
                            equipDefense += 600;
                        }
                        break;
                    case 0x15cf:
                        if (kind == 11) {
                            equipAttack += 900;
                            equipDefense += 900;
                        }
                        break;
                    case 0x15d1:
                    case 0x1825:
                        if (kind == 11) {
                            equipAttack += 500;
                            equipDefense += 500;
                        }
                        break;
                    case KOITSU:
                        equipAttack += 3000;
                        break;
                    case 0x1917:
                        if (kind == 11) {
                            equipAttack += 2500;
                        }
                        break;
                    case 0x1309:
                        equipAttack += 500;
                        equipDefense += 500;
                        break;
                    case RING_OF_MAGNETISM:
                        equipAttack -= 500;
                        equipDefense -= 500;
                        break;
                    case 0x1625:
                        equipAttack += 400;
                        break;
                    case 0x165d:
                        equipAttack -= 1000;
                        break;
                    case ROD_OF_SILENCE_KAY_EST:
                        equipDefense += 500;
                        break;
                    case FLINT:
                        equipAttack -= 300;
                        break;
                    case 0x1aba:
                        equipAttack += 600;
                        break;
                    }
                }
                if (stats->id == PETIT_MOTH &&
                        PLAYER(side).slots[sourceSlot].card.id == COCOON_OF_EVOLUTION) {
                    stats->attack = 0;
                    stats->defense = 2000;
                }
            }
            break;
        case 13:
            switch (stats->id) {
            case RELINQUISHED:
            case 0x1284:
                {
                    if (PLAYER(side).slots[sourceSlot].faceUp != 0) {
                        int id = PLAYER(side).slots[sourceSlot].card.id;
                        switch (id) {
                        case EMBODIMENT_OF_APOPHIS:
                            stats->attack = 1600;
                            stats->defense = 1800;
                            break;
                        case METAL_REFLECT_SLIME:
                            stats->attack = 0;
                            stats->defense = 3000;
                            break;
                        case 0x172f:
                            stats->attack = 1800;
                            stats->defense = 500;
                            break;
                        case STRONGHOLD_THE_MOVING_FORTRESS:
                            stats->attack = 0;
                            stats->defense = 2000;
                            break;
                        default:
                            stats->attack = Card_GetAttack(id);
                            stats->defense = Card_GetDefence(id);
                            break;
                        }
                    } else {
                        stats->attack = 0;
                        stats->defense = 0;
                    }
                    attack = 0;
                    defense = 0;
                }
                break;
            case CYBERDARK_HORN:
            case CYBERDARK_EDGE:
            case CYBERDARK_KEEL:
            case CYBERDARK_DRAGON:
                equipAttack += Card_GetAttack(PLAYER(side).slots[sourceSlot].card.id);
                break;
            }
            break;
        case 12:
            {
                if (PLAYER(side).slots[sourceSlot].card.id != 0 &&
                        !((PLAYER(side).slots[sourceSlot].flags >> 6) & 1) &&
                        (stats->mask24 & ((player != side) + 1)) <= 0) {
                    equipAttack += 200;
                }
            }
            break;
        }
    }
    if (!locked) {
        if (reverse) {
            stats->attack -= attack + equipAttack + auraAttack;
            stats->defense -= defense + equipDefense + auraDefense;
        } else {
            stats->attack += attack + equipAttack + auraAttack;
            stats->defense += defense + equipDefense + auraDefense;
        }
        if (Ov002_CountActiveCards(0x1951) != 0 && (stats->kind == 4 || (stats->flags & 16))) {
            stats->attack = 0;
        }
        if (Ov002_IsCardActiveAt(player, slot, 0x1955) != 0 &&
                Ov002_CountMonstersIncludingBattle(1 - player) == 2) {
            stats->attack *= 2;
        }
        {
            int n = Ov002_CountEffectiveSlotLinksById(player, slot, MIRROR_WALL);
            for (i = 0; i < n; i++) {
                stats->attack = (stats->attack + 1) >> 1;
            }
        }
        {
            int i, n = Ov002_CountActiveCardsOf(1 - player, DARK_DREADROUTE, -1);
            n += Ov002_CountActiveCardsOf(player, DARK_DREADROUTE, slot);
            for (i = 0; i < n; i++) {
                stats->attack = (stats->attack + 1) >> 1;
                stats->defense = (stats->defense + 1) >> 1;
            }
        }
    }
    if (stats->attack < 0) {
        stats->attack = 0;
    }
    if (stats->defense < 0) {
        stats->defense = 0;
    }
}
