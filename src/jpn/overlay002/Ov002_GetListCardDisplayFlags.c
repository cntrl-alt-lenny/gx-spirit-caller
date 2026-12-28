#include "../game/ov002_list.h"
#include "../game/ov002_effect_steps.h"

enum {
    LIST_FROM_FIELD = 1,
    LIST_FROM_HAND = 2,
    LIST_FROM_DECK = 4,
    LIST_FROM_GRAVE = 8,
    LIST_FROM_EXTRA_DECK = 16,
    LIST_FROM_REMOVED = 32,
    LIST_AREA_MASK = 0x3f,
    LIST_USED = 0x40,
    LIST_CANNOT_SUMMON = 0x80,
    LIST_TARGETED = 0x1000,
    LIST_OTHER_PLAYER = 0x8000
};

extern int Card_IsMonster(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindInGrave(int player, int copy);
extern s32 Ov002_FindInRemoved(u32 player, u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);

/* Where a card of the open list is, and the marks it gets. A hidden list shows only the area and
 * the owner. */
int Ov002_GetListCardDisplayFlags(int index) {
    Ov002CardWord *cards = LIST_CARDS;
    int link, target;
    int flags;
    int area = (u8)LIST_AREAS[index];
    Ov002Effect *effect;

    switch (area) {
    default:
        flags = LIST_FROM_FIELD;
        break;
    case HAND:
        flags = LIST_FROM_HAND;
        break;
    case DECK:
        flags = LIST_FROM_DECK;
        break;
    case GRAVE:
        flags = LIST_FROM_GRAVE;
        break;
    case EXTRA_DECK:
        flags = LIST_FROM_EXTRA_DECK;
        break;
    case REMOVED:
        flags = LIST_FROM_REMOVED;
        break;
    case 16:
        flags = 0;
        break;
    }
    if (Card_IsMonster(cards[index].id) && (area == GRAVE || area == REMOVED)) {
        if (area == GRAVE) {
            int graveIndex = Ov002_FindInGrave(cards[index].player, COPY(cards[index]));

            if (Ov002_CanSpecialSummonFromGrave(DUEL_INFO.localPlayer, cards[index].player,
                        graveIndex) == 0) {
                flags |= LIST_CANNOT_SUMMON;
            }
        }
        if (area == REMOVED) {
            int removedIndex = Ov002_FindInRemoved(cards[index].player, COPY(cards[index]));

            if (Ov002_CanSpecialSummonFromRemoved(DUEL_INFO.localPlayer, cards[index].player,
                        removedIndex) == 0) {
                flags |= LIST_CANNOT_SUMMON;
            }
        }
        switch (cards[index].unk15) {
        case 1:
            flags |= 0x200;
            break;
        case 2:
            flags |= 0x100;
            break;
        }
    }
    if (cards[index].used) {
        flags |= LIST_USED;
    }
    if (area == REMOVED) {
        u32 location = Ov002_FindCard(COPY(cards[index]));

        if ((u8)((u16)location >> 8) == REMOVED) {
            int value = (u8)DUEL.players[(u8)location & 1].removedValues[(u16)(location >> 16)];

            switch (value) {
            case 0x40:
                flags |= 0x400;
                break;
            case 0x80:
                flags = (flags & LIST_AREA_MASK) | 0x800;
                break;
            }
        }
    }
    for (link = EFFECTS.current - 1; link >= 0; link--) {
        effect = &LINKS[link];
        for (target = 0; target < effect->targetCount; target++) {
            int targetCopy = Ov002_GetTargetCopy(effect, target);
            int copy = COPY(cards[index]);

            if (targetCopy == copy) {
                u32 location = Ov002_GetTargetSlot(effect, target);

                if (area == (u8)((u16)location >> 8)) {
                    flags |= LIST_TARGETED;
                }
            }
        }
    }
    {
        int player = cards[index].player;

        if (CARD_LIST.mode == LIST_HIDDEN) {
            flags &= LIST_AREA_MASK;
        }
        if ((DUEL_INFO.localPlayer ^ 1) == player) {
            flags |= LIST_OTHER_PLAYER;
        } else {
            flags &= ~LIST_OTHER_PLAYER;
        }
    }
    return flags;
}
