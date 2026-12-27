#include "../game/ov002_list.h"
#include "../game/ov002_chain.h"

extern char data_ov002_022cf814[];
enum { LIST_OTHER_PLAYER = 0x8000, LIST_TARGETED = 0x1000, LIST_AREA_MASK = 0x3f };
extern int Card_IsMonster(int id);
extern u32 Ov002_FindCard(int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(u32, u32);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int func_ov002_021c3528(int, int, int);
struct node;
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);

int Ov002_GetListCardDisplayFlags(int index) {
    Ov002CardWord *cards = LIST_CARDS;
    int link, target;
    int flags;
    int area = (u8)LIST_AREAS[index];
    Ov002Effect *effect;

    switch (area) {
    default:
        flags = 1;
        break;
    case HAND:
        flags = 2;
        break;
    case DECK:
        flags = 4;
        break;
    case GRAVE:
        flags = 8;
        break;
    case EXTRA_DECK:
        flags = 16;
        break;
    case REMOVED:
        flags = 32;
        break;
    case 16:
        flags = 0;
        break;
    }
    if (Card_IsMonster(cards[index].id) && (unsigned)(area - GRAVE) <= 1) {
        if (area == GRAVE) {
            int pileIndex = Ov002_FindInGrave(cards[index].player, COPY(cards[index]));
            if (func_ov002_021c3304(DUEL_INFO.localPlayer, cards[index].player, pileIndex) == 0) {
                flags |= 0x80;
            }
        }
        if (area == REMOVED) {
            int pileIndex = Ov002_FindInRemoved(cards[index].player, COPY(cards[index]));
            if (func_ov002_021c3528(DUEL_INFO.localPlayer, cards[index].player, pileIndex) == 0) {
                flags |= 0x80;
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
        flags |= 0x40;
    }
    if (area == REMOVED) {
        u32 location = Ov002_FindCard(COPY(cards[index]));
        if ((u8)((u16)location >> 8) == REMOVED) {
            int value =
                    (u8) * (u16 *)(data_ov002_022cf814 + ((u8)location & 1) * sizeof(Ov002Player) +
                                   (u16)(location >> 16) * 2);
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
                u32 location = Ov002_GetTargetSlot((struct node *)effect, target);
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
