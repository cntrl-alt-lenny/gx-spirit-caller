#include "game/card_ids.h"
#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;

/* ov002_decision_cards.h has these two. */
enum { ROYAL_DECREE = 0x1302, ELEMENTAL_HERO_WILDHEART = 0x194e };
enum { CARD_TYPE_TRAP = 0x17, SPELL_TRAP_ICON_CONTINUOUS = 4 };

struct Card { u32 id:13; u32 pad:8; u32 used:1; u32 rest:10; };

/* What is negated on the field, filled by Ov002_CollectEffectNegationFlags. The arrays are indexed
 * by the player whose cards are negated. */
struct State {
    int trapsNegated[2];            /* 1: all Traps; 2: all but Royal Decree */
    int spellsNegated[2];
    int monsterEffectsNegated[2];   /* 1, or the serial of the card that negates */
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};

extern unsigned char gOv002_Duel[];
extern void Ov002_CollectEffectNegationFlags(struct State *state);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
extern int IsValue12D3Or147E(int card);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_CountSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_IsTrapMonster(int player,int slot);
extern int Ov002_IsEquipCardAt(int player,int slot,int id);
extern int Ov002_CountActiveAttackMonstersWithBattle(int player, int cardId);
extern int Ov002_HasDisablingLinkFromSlot(int sourcePlayer,int sourceSlot,int player,int targetSlot);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_SetSlotEffectsDisabled(int player, int slot, int disabled);

/* Works out for every field slot whether its effects are disabled, and stores each change.
 * Returns 1 if any slot changed. */
int Ov002_UpdateDisabledSlotEffects(void) {
    struct State state;
    int player, slot, otherSlot, otherPlayer;
    int changed = 0, hasCyberAttack;
    struct Card *card;
    unsigned char *row, *otherRow;
    struct Card *otherCard;
    int disabled, cardId;
    Ov002_CollectEffectNegationFlags(&state);
    /* row steps by one slot: +0x34 serial, +0x36 battle position, +0x38 face up, +0x3c counter,
     * +0x40 flags. */
    for (player = 0; player < 2; player++) {
        row = gOv002_Duel + (player & 1) * 0x868;
        card = (struct Card *)(row + 0x30);
        for (slot = 0; slot <= FIELD_SLOT;
                slot++, card = (struct Card *)((char *)card + 20), row += 20) {
            disabled = 0;
            cardId = card->id;
            if (cardId && *(u16 *)(row + 0x38) &&
                    !(((*(u32 *)(row + 0x40) >> 1) | (*(u32 *)(row + 0x40) >> 2)) & 1) &&
                    !IsValue12D3Or147E(cardId)) {
                if (slot <= LAST_MONSTER_SLOT && Card_IsEffectMonster(cardId) &&
                        !Ov002_SlotHasEffect(player, slot, VEHICROID_CONNECTION_ZONE)) {
                    int ownId = Ov002_GetSlotCardId(player, slot);
                    if (ownId == 0x1437 || ownId == ELEMENTAL_HERO_WILDHEART || ownId == 0x19c3) {
                        /* For these monsterEffectsNegated only counts below their own serial. */
                        if (state.monsterEffectsNegated[player])
                            disabled = state.monsterEffectsNegated[player] < *(u16 *)(row + 0x34);
                    } else {
                        if (state.monsterEffectsNegated[player]) disabled = 1;
                        if (state.defenceMonstersNegated && *(u16 *)(row + 0x36)) disabled = 1;
                    }
                    if (Ov002_IsSlotProhibited(player, slot)) disabled = 1;
                    if (card->used) disabled = 1;
                    if (Card_GetFlipKind(cardId) == 1) {
                        if (state.flipEffectsNegated) disabled = 1;
                        if (Ov002_SlotHasEffect(player, slot, 0x1433)) disabled = 1;
                    }
                    if (Ov002_SlotHasEffect(player, slot, LEVEL_MODULATION)) disabled = 1;
                    if (Ov002_CountSlotLinksById(player, slot, 0x1a6d)) disabled = 1;
                    if (Card_GetType(cardId) == 9) {
                        if (Ov002_CountEnabledSlotLinksById(player, slot, FOSSIL_EXCAVATION))
                            disabled = 1;
                    }
                }
                if (slot >= MONSTER_SLOTS || Ov002_IsTrapMonster(player, slot)) {
                    if (Card_GetType(cardId) == CARD_TYPE_TRAP &&
                            !((*(u32 *)(row + 0x40) >> 9) & 1)) {
                        if (state.trapsNegated[player] == 2 && cardId != ROYAL_DECREE) disabled = 1;
                        else if (state.trapsNegated[player] == 1) disabled = 1;
                        if (state.continuousTrapsNegated &&
                                Card_GetIcon(cardId) == SPELL_TRAP_ICON_CONTINUOUS)
                            disabled = 1;
                    } else {
                        if (state.spellsNegated[player]) disabled = 1;
                        if (state.continuousSpellsNegated &&
                                Card_GetIcon(cardId) == SPELL_TRAP_ICON_CONTINUOUS)
                            disabled = 1;
                    }
                    if (state.equipsNegated && Ov002_IsEquipCardAt(player, slot, cardId))
                        disabled = 1;
                    if (state.fieldSpellsNegated && slot == FIELD_SLOT) disabled = 1;
                    if (Ov002_SlotHasEffect(player, slot, BLUE_EYES_SHINING_DRAGON)) disabled = 1;
                    if (!disabled) {
                        /* A link from this card to one of these monsters can disable it. */
                        for (otherPlayer = 0; otherPlayer < 2; otherPlayer++) {
                            hasCyberAttack = Ov002_CountActiveAttackMonstersWithBattle(
                                    otherPlayer, 0x1a07);
                            otherRow = gOv002_Duel + (otherPlayer & 1) * 0x868;
                            otherSlot = 0;
                            otherCard = (struct Card *)(otherRow + 0x30);
                            for (; otherSlot <= LAST_MONSTER_SLOT; otherRow += 20,
                                    otherCard = (struct Card *)((char *)otherCard + 20),
                                    otherSlot++) {
                                int targetId = Ov002_GetSlotCardId(otherPlayer, otherSlot);
                                switch (targetId) {
                                case SILENT_SWORDSMAN_LV3:
                                    if (otherPlayer != player &&
                                            Card_GetType(cardId) != CARD_TYPE_TRAP) {
                                        u32 flags = *(u32 *)(otherRow + 0x40);
                                        if (*(u16 *)(otherRow + 0x38) & ~((flags >> 6) & 1) &
                                                ~(((flags >> 1) | (flags >> 2)) & 1)) {
                                            if (Ov002_HasDisablingLinkFromSlot(
                                                        player, slot, otherPlayer, otherSlot))
                                                disabled = 1;
                                        }
                                    }
                                    break;
                                case 0x172e:
                                    if (otherPlayer != player) {
                                        u32 flags = *(u32 *)(otherRow + 0x40);
                                        if (*(u16 *)(otherRow + 0x38) & ~((flags >> 6) & 1) &
                                                ~(((flags >> 1) | (flags >> 2)) & 1)) {
                                            if (Ov002_HasDisablingLinkFromSlot(
                                                        player, slot, otherPlayer, otherSlot))
                                                disabled = 1;
                                        }
                                    }
                                    break;
                                case 0x1a1d:
                                    if (*(u32 *)(otherRow + 0x3c) == BATTERYMAN_D) {
                                        u32 flags = *(u32 *)(otherRow + 0x40);
                                        if (*(u16 *)(otherRow + 0x38) & ~((flags >> 6) & 1) &
                                                ~(((flags >> 1) | (flags >> 2)) & 1)) {
                                            if (Ov002_HasDisablingLinkFromSlot(
                                                        player, slot, otherPlayer, otherSlot))
                                                disabled = 1;
                                        }
                                    }
                                    break;
                                }
                                if (hasCyberAttack && otherCard->id &&
                                        Ov002_GetSlotType(otherPlayer, otherSlot) == 7) {
                                    if (Ov002_HasDisablingLinkFromSlot(
                                                player, slot, otherPlayer, otherSlot))
                                        disabled = 1;
                                }
                            }
                        }
                    }
                }
                if ((*(u32 *)(row + 0x40) >> 7) & 1) disabled = 1;
            }
            if (disabled != ((*(u32 *)(row + 0x40) >> 6) & 1)) {
                Ov002_SetSlotEffectsDisabled(player, slot, disabled);
                changed = 1;
            }
        }
    }
    return changed;
}
