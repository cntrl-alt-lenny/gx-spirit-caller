#include "../game/deck.h"

typedef struct {
    char pad00[8];
    u16 count;
    u16 data[1];
} DeckFile;

/* Each of the three lists starts with its own count. */
int Deck_Load(DeckCards *deck, const char *path) {
    DeckFile *file = File_Load(path, 4, 0);
    u16 *next;
    u32 i;

    MIi_CpuClear16(0, deck, sizeof(*deck));
    deck->count = file->count;
    next = file->data;
    for (i = 0; i < deck->count; i++) {
        deck->cards[i] = *next++;
    }
    deck->fusionCount = *next++;
    for (i = 0; i < deck->fusionCount; i++) {
        deck->fusion[i] = *next++;
    }
    deck->sideCount = *next++;
    for (i = 0; i < deck->sideCount; i++) {
        deck->side[i] = *next++;
    }
    Task_Invoke(file);
    return 1;
}
