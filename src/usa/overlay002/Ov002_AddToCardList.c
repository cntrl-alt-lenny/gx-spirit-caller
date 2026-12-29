#include "../game/ov002_field.h"
#include "../game/ov002_list_actions.h"

extern char gOv002_Duel_Slots[];
extern char gOv002_Duel_Hand[];
extern char gOv002_Duel_Deck[];
extern char gOv002_Duel_ExtraDeck[];
extern char gOv002_Duel_Grave[];
extern char gOv002_Duel_RemovedCards[];
typedef struct {
    u32 bits;
} ListWord;
/* The original reloads count after copying the card and before storing the area. */
extern struct {
    int player, mode, chosen;
    volatile u32 count;
} gOv002_CardList;
extern ListWord gOv002_CardListCards[];
extern u16 gOv002_CardListAreas[];
#define LIST_COUNT gOv002_CardList.count
#define LIST_AREAS gOv002_CardListAreas
#define LIST_CARDS gOv002_CardListCards

void Ov002_AddToCardList(int player, int area, int sourceIndex) {
    ListWord card;
    unsigned int entry;

    switch (area) {
    case EXTRA_DECK:
        card = ((ListWord *)(gOv002_Duel_ExtraDeck +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = EXTRA_DECK;
        break;
    case DECK:
        card = ((ListWord *)(gOv002_Duel_Deck +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = DECK;
        break;
    case GRAVE:
        card = ((ListWord *)(gOv002_Duel_Grave +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = GRAVE;
        break;
    case REMOVED:
        card = ((ListWord *)(gOv002_Duel_RemovedCards +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = REMOVED;
        break;
    case HAND:
        card = ((ListWord *)(gOv002_Duel_Hand +
                             (player & 1) * (int)sizeof(Ov002Player)))[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = HAND;
        break;
    default:
        card = *(ListWord *)(gOv002_Duel_Slots + (player & 1) * (int)sizeof(Ov002Player) +
                             area * (int)sizeof(Ov002Slot));
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = area;
        break;
    }
    LIST_COUNT += LIST_COUNT < 255 ? 1 : 0;
}
