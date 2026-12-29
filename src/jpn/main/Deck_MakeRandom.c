#include "../game/card_tables.h"

/* Build the main and side decks from owned cards. Fusion cards have a separate draw. */
#include "game/deck_cards.h"

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern unsigned int Save_IsGameCleared(void);
extern unsigned int Card_GetId(int index);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetDeckLimit(int id);
extern unsigned char Card_GetOwnedCount(int id);
extern int Card_HasSameName(int first, int second);
extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int rand(void);
extern void Runtime_SetRandomSeed(u32 seed);

void Deck_MakeRandom(DeckCards *deck, u32 seed) {
    int slot, k;
    /* The count is unsigned for allocation, but the loop uses a signed comparison. */
    unsigned int total = gCardTableLength;
    int lowLevel = 0, nonMonsters = 0, highPicked = 0, nonMonstersPicked = 0, monsterPicked = 0,
        poolSize = 0;
    int *pool = Memory_AllocForGroup(total * 4, 4, 0);
    int usedForbidden = 0;
    u32 gameCleared = Save_IsGameCleared();
    u32 length, j;
    int i, card, index, limit;

    Runtime_SetRandomSeed(seed);
    deck->count = 0;
    deck->fusionCount = 0;
    deck->sideCount = 0;
    for (i = 1; i < (int)total; i++) {
        card = Card_GetId(i);
        if (Card_IsToken(card)) {
            continue;
        }
        if (!Card_GetOwnedCount(card)) {
            continue;
        }
        if (Card_IsFusion(card)) {
            if (deck->fusionCount < 15) {
                deck->fusion[deck->fusionCount++] = card;
            } else {
                index = (rand() * 16) / 32768;
                if (index < 15) {
                    deck->fusion[index] = card;
                }
            }
        } else {
            if (!Card_IsMonster(card)) {
                nonMonsters++;
            } else if ((int)Card_GetLevel(card) < 5) {
                lowLevel++;
            }
            pool[poolSize++] = card;
        }
    }
    while (deck->count < 40) {
        int card, copies;
        u32 q;
        int equivalent;

        index = (rand() * poolSize) / 32768;
        for (;;) {
            card = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            length = deck->count;
            for (j = 0; j < length; j++) {
                copies += (card == deck->cards[j]);
            }
            if (copies >= Card_GetOwnedCount(card)) {
                continue;
            }
            limit = Card_GetDeckLimit(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->cards[deck->count++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            equivalent = 0;
            for (q = 0; q < deck->count; q++) {
                equivalent += Card_HasSameName(card, deck->cards[q]);
            }
            if (equivalent >= 3) {
                continue;
            }
            if (lowLevel >= 20 && nonMonsters >= 20) {
                if ((int)Card_GetLevel(card) >= 5) {
                    if (monsterPicked >= 30 || highPicked >= 4) {
                        continue;
                    }
                    monsterPicked++;
                    deck->cards[deck->count++] = card;
                    highPicked++;
                } else if (Card_IsMonster(card)) {
                    if (monsterPicked >= 30) {
                        continue;
                    }
                    monsterPicked++;
                    deck->cards[deck->count++] = card;
                } else {
                    if (nonMonstersPicked >= 20) {
                        continue;
                    }
                    nonMonstersPicked++;
                    deck->cards[deck->count++] = card;
                }
            } else {
                deck->cards[deck->count++] = card;
            }
            break;
        }
    }
    for (slot = 0; slot < 15; slot++) {
        int copies;

        index = (rand() * poolSize) / 32768;
        for (k = 0; k < poolSize; k++) {
            card = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            for (j = 0; j < deck->count; j++) {
                copies += (card == deck->cards[j]);
            }
            for (j = 0; j < deck->sideCount; j++) {
                copies += (card == deck->side[j]);
            }
            if (copies >= Card_GetOwnedCount(card)) {
                continue;
            }
            limit = Card_GetDeckLimit(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->side[deck->sideCount++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            copies = 0;
            for (j = 0; j < deck->count; j++) {
                copies += Card_HasSameName(card, deck->cards[j]);
            }
            for (j = 0; j < deck->sideCount; j++) {
                copies += Card_HasSameName(card, deck->side[j]);
            }
            if (copies >= 3) {
                continue;
            }
            deck->side[deck->sideCount++] = card;
            break;
        }
    }
    Memory_FreeBlock(pool);
}
