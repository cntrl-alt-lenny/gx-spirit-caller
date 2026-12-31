#include "../game/ov002_list_entries.h"
#include "../game/ov002_field.h"
#include "../game/ov002_list_actions.h"

/* The original reloads count after copying the card and before storing the area. */
extern struct {
    int player, mode, chosen;
    volatile u32 count;
} gOv002_CardList;
#define LIST_COUNT gOv002_CardList.count

void Ov002_AddToCardList(int player, int area, int sourceIndex) {
    Ov002CardWord card;
    unsigned int entry;

    switch (area) {
    case EXTRA_DECK:
        card = DUEL.players[player & 1].extra[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = EXTRA_DECK;
        break;
    case DECK:
        card = DUEL.players[player & 1].deck[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = DECK;
        break;
    case GRAVE:
        card = DUEL.players[player & 1].grave[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = GRAVE;
        break;
    case REMOVED:
        card = DUEL.players[player & 1].removed[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = REMOVED;
        break;
    case HAND:
        card = DUEL.players[player & 1].hand[sourceIndex];
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = HAND;
        break;
    default:
        card = SLOT(player, area).card;
        entry = LIST_COUNT;
        LIST_CARDS[entry] = card;
        LIST_AREAS[LIST_COUNT] = area;
        break;
    }
    LIST_COUNT += LIST_COUNT < 255 ? 1 : 0;
}
