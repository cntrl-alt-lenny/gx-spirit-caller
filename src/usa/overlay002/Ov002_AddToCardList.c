#include "../game/ov002_field.h"

extern char data_ov002_022cf0bc[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022cf2ec[];
extern char data_ov002_022cf42c[];
extern char data_ov002_022cf4a4[];
extern char data_ov002_022cf65c[];
typedef struct {
    u32 bits;
} ListWord;
/* The original reloads count after copying the card and before storing the area. */
extern struct {
    int player, mode, chosen;
    volatile u32 count;
} data_ov002_022cdb98;
extern ListWord data_ov002_022cdba8[];
extern u16 data_ov002_022cdfa8[];
#define LIST_COUNT data_ov002_022cdb98.count
#define LIST_AREAS data_ov002_022cdfa8
#define LIST_CARDS data_ov002_022cdba8

void Ov002_AddToCardList(int player, int area, int sourceIndex) {
    ListWord card;
    unsigned int entry;

    switch (area) {
    case EXTRA_DECK:
        card = ((ListWord *)(data_ov002_022cf42c +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = EXTRA_DECK;
        break;
    case DECK:
        card = ((ListWord *)(data_ov002_022cf2ec +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = DECK;
        break;
    case GRAVE:
        card = ((ListWord *)(data_ov002_022cf4a4 +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = GRAVE;
        break;
    case REMOVED:
        card = ((ListWord *)(data_ov002_022cf65c +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = REMOVED;
        break;
    case HAND:
        card = ((ListWord *)(data_ov002_022cf1ac +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = HAND;
        break;
    default:
        card = *(ListWord *)(data_ov002_022cf0bc + (player & 1) * (int)sizeof(Ov002Player) +
                             area * (int)sizeof(Ov002Slot));
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = area;
        break;
    }
    LIST_COUNT += LIST_COUNT < 255 ? 1 : 0;
}
