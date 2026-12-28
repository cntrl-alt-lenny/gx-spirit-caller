#include "game/card_ids.h"
#include "game/ov002_decision_cards.h"
#include "game/ov002_core.h"
#include "game/ov002_areas.h"

#include "game/ov002_card_word.h"

/* Use byte labels here to keep the original order of the player and slot loads. */
typedef struct { Ov002CardWord card; char rest[16]; } AttackSlot;
extern char gOv002_Duel[], gOv002_DuelInfo[], data_ov002_022d008c[];
#define LOCAL_PLAYER (*(int *)(gOv002_DuelInfo + 4))
#define ACTION_BLOCK_REASON (*(int *)(data_ov002_022d008c + 0xd80))
#define PLAYER_OFFSET(p) (((p) & 1) * 0x868)
#define SLOT_OFFSET(s) ((s) * (int)sizeof(AttackSlot))
#define COPY(word) ((word).index * 2 + (word).player)

/* Cards this file checks that no shared list it includes names. */
enum { BURST_STREAM_OF_DESTRUCTION = 0x175b, UNION_ATTACK = 0x1890 };

/* Shown as the reason the card cannot attack. */
enum { MESSAGE_ATTACK_PROHIBITED = 0x10, MESSAGE_CANNOT_ATTACK = 0x13 };

extern char gOv002_HandCounts[], gOv002_Duel_DeckCount[], gOv002_Duel_SlotCounter[],
        gOv002_Duel_SlotFlags[];
extern char gOv002_Duel_FieldZoneCounter[];      /* the counter of the first player's field spell zone */
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSpellTrapsCounterAtLeast(int player, int id, int minimum);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player, int cardId);
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_HasDirectAttackBlocker(int player);
extern int Ov002_PassesDirectAttackRestrictions(int player, int slot);
extern int Ov002_CountEnabledCardsWithCounter(int player, int cardId, int counter);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
extern int Ov002_CountTributableMonstersExcept(int player, int excludeKey);

#define SLOT_FLAGS (*(u32 *)(flags + slotOffset))
#define ANY_OF_BITS_16_TO_18 \
    (((SLOT_FLAGS >> 16) & 1) || ((SLOT_FLAGS >> 17) & 1) || ((SLOT_FLAGS >> 18) & 1))
#define FAIL { goto cannot_attack; }

/* Whether the monster may attack. With declaring set, the checks that come with
 * declaring an attack are made too, also whether its costs can be paid. Nothing is paid here. */
int Ov002_PassesAttackRestrictions(int player, int slot, int declaring) {
    int id, slotOffset, row, effectsOn, type, level, attack, spellImmunity, trapImmunity, opponent;
    int ownSpellImmune, otherSpellImmune, otherTrapImmune;
    char *flags;
    Ov002CardStats stats;

    id = Ov002_GetSlotCardId(player, slot);
    slotOffset = SLOT_OFFSET(slot);
    row = PLAYER_OFFSET(player);
    flags = gOv002_Duel_SlotFlags + row;
    effectsOn = !((SLOT_FLAGS >> 6) & 1);
    if ((SLOT_FLAGS >> 24) & 1) FAIL;
    if (Ov002_IsSlotProhibited(player, slot)) {
        if (player == LOCAL_PLAYER) ACTION_BLOCK_REASON = MESSAGE_ATTACK_PROHIBITED;
        return 0;
    }
    if (Ov002_CountActiveCardsOf(player, ULTIMATE_TYRANNO, -1)) {
        if (id != ULTIMATE_TYRANNO || *(int *)(gOv002_Duel_SlotCounter + row + slotOffset) == 0) {
            int i;
            char *p = gOv002_Duel + row;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++, p += sizeof(AttackSlot)) {
                if (i != slot && Ov002_GetSlotCardId(player, i) == ULTIMATE_TYRANNO &&
                        *(int *)(p + 0x3c) != 0) FAIL;
            }
        }
    }
    Ov002_ComputeCardStats(player, slot, &stats);
    type = stats.kind;
    level = stats.level;
    attack = stats.attack;
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (Ov002_CountEffectiveSlotLinksById(player, slot, EKIBYO_DRAKMORD)) FAIL;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, MASK_OF_THE_ACCURSED)) FAIL;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, FLINT)) FAIL;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, SPELLBINDING_CIRCLE)) FAIL;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, SHADOW_SPELL)) FAIL;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, NIGHTMARE_WHEEL)) FAIL;
    otherTrapImmune = trapImmunity & 2;
    if (otherTrapImmune <= 0 &&
            Ov002_CountEnabledSpellTrapsCounterAtLeast(1 - player, WALL_OF_REVEALING_LIGHT,
                    attack)) FAIL;
    ownSpellImmune = spellImmunity & 1;
    if (ownSpellImmune <= 0 && Ov002_CountSpellTrapsBelowCounterLimit(player,
            NIGHTMARE_S_STEELCAGE)) FAIL;
    otherSpellImmune = spellImmunity & 2;
    if (otherSpellImmune <= 0 && Ov002_CountSpellTrapsBelowCounterLimit(1 - player,
            NIGHTMARE_S_STEELCAGE)) FAIL;
    if (Ov002_CountActiveCardsExceptSides(0x14a1, player, spellImmunity) &&
            ANY_OF_BITS_16_TO_18) FAIL;
    if (level >= 4 && Ov002_CountActiveCardsExceptSides(GRAVITY_BIND, player, trapImmunity)) FAIL;
    if (Ov002_CountActiveCards(THE_DARK_DOOR)) {
        int copy = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, THE_DARK_DOOR);
        if (copy >= 0 &&
                copy != COPY(((AttackSlot *)(gOv002_Duel + row + 0x30 + slotOffset))->card)) FAIL;
    }
    if (Ov002_CountEnabledSlotLinksById(player, slot, 0x1280)) FAIL;
    if (Ov002_CountEnabledSlotLinksById(player, slot, INVITATION_TO_A_DARK_SLEEP)) FAIL;
    if (Ov002_CountEnabledSlotLinksById(player, slot, THE_UNHAPPY_GIRL)) FAIL;
    if (Ov002_CountActiveCards(THOUSAND_EYES_RESTRICT) - (id == THOUSAND_EYES_RESTRICT) > 0) FAIL;
    opponent = 1 - player;
    if (Ov002_CountActiveCardsOf(opponent, 0x1865, -1) && ANY_OF_BITS_16_TO_18) FAIL;
    if (Ov002_SlotHasEffect(player, slot, LEVEL_MODULATION)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, 0x1208)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, TRIBUTE_DOLL)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, 0x156a)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, 0x1900)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, SILENT_FIEND)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, FAKE_HERO)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, RITUAL_FOREGONE)) FAIL;
    if (Ov002_SlotHasEffect(player, slot, INSTANT_FUSION)) FAIL;
    if (Ov002_SlotHasEffectValue(player, slot, MAGICIANS_UNITE, 0)) FAIL;
    if (Ov002_SlotHasEffectValue(player, slot, UNION_ATTACK, 1)) FAIL;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) &&
            !Ov002_SlotHasEffect(player, slot, DIFFUSION_WAVE_MOTION)) FAIL;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FEATHER_SHOT)) {
        AttackSlot *slots = (AttackSlot *)(gOv002_Duel + row + 0x30);
        if (COPY(((AttackSlot *)((char *)slots + slotOffset))->card) !=
                Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, FEATHER_SHOT)) FAIL;
    }
    if (Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, 0x1a02, 2)) FAIL;
    if (ownSpellImmune <= 0 && Ov002_SlotHasEffect(player, PLAYER_EFFECTS, MISFORTUNE)) FAIL;
    switch (id) {
    case BLUE_EYES_WHITE_DRAGON_0FA6:
    case BLUE_EYES_WHITE_DRAGON_0FA7:
        if (!Ov002_SlotHasEffect(player, slot, BURST_STREAM_OF_DESTRUCTION) &&
                Ov002_SlotHasEffect(player, PLAYER_EFFECTS, BURST_STREAM_OF_DESTRUCTION)) FAIL;
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x15e0) == 0) {
            break;
        }
        FAIL;
    case RED_EYES_B_DRAGON:
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, INFERNO_FIRE_BLAST) == 0) {
            break;
        }
        FAIL;
    case MANGA_RYU_RAN:
    case TOON_MERMAID:
    case TOON_SUMMONED_SKULL:
    case BLUE_EYES_TOON_DRAGON:
    case TOON_MASKED_SORCERER:
    case TOON_GEMINI_ELF:
    case 0x1565:
    case TOON_GOBLIN_ATTACK_FORCE:
        if (effectsOn && ANY_OF_BITS_16_TO_18) FAIL;
        break;
    case 0x1622:
        if (effectsOn) {
            if (Ov002_CountFieldCardsIncludingBattle(player) > 1) FAIL;
            if (*(int *)(gOv002_HandCounts + row) == 0) {
                break;
            }
            FAIL;
        }
        break;
    case METAL_REFLECT_SLIME:
    case METAL_FIEND_TOKEN:
        if (id == ((AttackSlot *)(gOv002_Duel + row + 0x30 + slotOffset))->card.id) FAIL;
        break;
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case 0x19c8:
        if (Ov002_SlotHasEffect(player, slot, TIME_WIZARD) == 0) {
            break;
        }
        FAIL;
    case 0x161b:
        if (effectsOn && ANY_OF_BITS_16_TO_18) FAIL;
        break;
    case 0x17c7:
    case 0x17c8:
        if (effectsOn && (((SLOT_FLAGS >> 16) & 1) || ((SLOT_FLAGS >> 18) & 1))) FAIL;
        break;
    }
    if (!Ov002_HasDirectAttackBlocker(opponent) && !Ov002_PassesDirectAttackRestrictions(player,
            slot)) FAIL;
    if (declaring) {
        if (otherSpellImmune <= 0 &&
                Ov002_CountSpellTrapsBelowCounterLimit(opponent, SWORDS_OF_REVEALING_LIGHT)) FAIL;
        if (type != 7 && Ov002_CountEffectiveSlotLinksById(player, slot, PARALYZING_POTION)) FAIL;
        if (attack >= 1500 && Ov002_CountActiveCardsExceptSides(MESSENGER_OF_PEACE, player,
                spellImmunity)) FAIL;
        if (type == 10 && otherSpellImmune <= 0 && Ov002_CountActiveCardsOf(opponent,
                INSECT_BARRIER, -1)) FAIL;
        if (Ov002_SlotHasEffect(player, slot, 0x12d1)) FAIL;
        if (Ov002_CountActiveCardsExceptSides(ARRAY_OF_REVEALING_LIGHT, player, spellImmunity) &&
                ANY_OF_BITS_16_TO_18) {
            if (type == *(int *)(gOv002_Duel_FieldZoneCounter + row)) FAIL;
            if (type == *(int *)(gOv002_Duel_FieldZoneCounter + PLAYER_OFFSET(opponent))) FAIL;
        }
        if ((trapImmunity & 1) <= 0 &&
                Ov002_CountEnabledCardsWithCounter(player, THE_REGULATION_OF_TRIBE, type)) FAIL;
        if (otherTrapImmune <= 0 &&
                Ov002_CountEnabledCardsWithCounter(opponent, THE_REGULATION_OF_TRIBE, type)) FAIL;
        if (otherTrapImmune <= 0 && Ov002_CountActiveCardsOf(opponent, ELEMENTAL_ABSORBER, -1)) {
            int i;
            for (i = 1; i <= 6; i++) {
                if ((stats.flags & (1 << i)) && Ov002_CountEnabledCardsWithCounter(opponent,
                        ELEMENTAL_ABSORBER, i)) FAIL;
            }
        }
        if (attack >= 1900 && Ov002_CountActiveCards(0x1523)) FAIL;
        if (Ov002_SlotHasEffect(player, slot, HARPIE_LADY_3)) FAIL;
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, THREATENING_ROAR)) FAIL;
        if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, 0x172d)) FAIL;
        switch (id) {
        case 0x1441:
            if (effectsOn == 0) {
                break;
            }
            FAIL;
        case 0x14db:
            if (!effectsOn) {
                break;
            }
            if (Ov002_CountFaceUpMonstersOfTypeExcept(player, 1, slot) != 0) {
                break;
            }
            FAIL;
        case 0x1813:
        case 0x1815:
        case 0x195a:
            FAIL;
        case SUPER_CONDUCTOR_TYRANNO:
            if (Ov002_SlotHasEffect(player, slot, TIME_WIZARD) != 0) FAIL;
            break;
        }
    }
    if (declaring) {
        int cost = 0;
        if (effectsOn) {
            switch (id) {
            case DARK_ELF:
            case 0x18a4:
                cost = 1000;
                break;
            case MANGA_RYU_RAN:
            case TOON_MERMAID:
            case TOON_SUMMONED_SKULL:
            case BLUE_EYES_TOON_DRAGON:
                cost = 500;
                break;
            case PANTHER_WARRIOR:
            case INSECT_QUEEN:
                if (!Ov002_CountTributableMonstersExcept(player,
                        (unsigned short)((unsigned char)player |
                                ((unsigned char)slot << 8)))) return 0;
                break;
            }
        }
        if (otherSpellImmune <= 0) {
            int cards = Ov002_CountActiveCardsOf(opponent, GRAVEKEEPERS_SERVANT, -1);
            if (*(u32 *)(gOv002_Duel_DeckCount + row) < cards) FAIL;
        }
        {
            int tolls = Ov002_CountActiveCardsExceptSides(TOLL, player, spellImmunity);
            int threshold = tolls * 500 + cost;
            if (*(int *)(gOv002_Duel + row) <= threshold) FAIL;
        }
    }
    return 1;
cannot_attack:
    if (player == LOCAL_PLAYER) ACTION_BLOCK_REASON = MESSAGE_CANNOT_ATTACK;
    return 0;
}
