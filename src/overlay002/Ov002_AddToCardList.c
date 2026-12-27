#include "game/ov002_field.h"

extern char data_ov002_022cf19c[];
extern char data_ov002_022cf28c[];
extern char data_ov002_022cf3cc[];
extern char data_ov002_022cf50c[];
extern char data_ov002_022cf584[];
extern char data_ov002_022cf73c[];
typedef struct {
    u32 bits;
} ListWord;
/* The original reloads count after copying the card and before storing the area. */
extern struct {
    int player, mode, chosen;
    volatile u32 count;
} data_ov002_022cdc78;
extern ListWord data_ov002_022cdc88[];
extern u16 data_ov002_022ce088[];
#define LIST_COUNT data_ov002_022cdc78.count
#define LIST_AREAS data_ov002_022ce088
#define LIST_CARDS data_ov002_022cdc88

void Ov002_AddToCardList(int player, int area, int sourceIndex) {
    ListWord card;
    unsigned int entry;

    switch (area) {
    case EXTRA_DECK:
        card = ((ListWord *)(data_ov002_022cf50c +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = EXTRA_DECK;
        break;
    case DECK:
        card = ((ListWord *)(data_ov002_022cf3cc +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = DECK;
        break;
    case GRAVE:
        card = ((ListWord *)(data_ov002_022cf584 +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = GRAVE;
        break;
    case REMOVED:
        card = ((ListWord *)(data_ov002_022cf73c +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = REMOVED;
        break;
    case HAND:
        card = ((ListWord *)(data_ov002_022cf28c +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = HAND;
        break;
    default:
        card = *(ListWord *)(data_ov002_022cf19c + (player & 1) * (int)sizeof(Ov002Player) +
                             area * (int)sizeof(Ov002Slot));
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = area;
        break;
    }
    LIST_COUNT += LIST_COUNT < 255 ? 1 : 0;
}
