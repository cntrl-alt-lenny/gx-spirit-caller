#include "game/card_properties.h"
#include "game/card_tests.h"
#include "game/card_text.h"
#include "game/deck.h"
#include "game/runtime_state.h"
#include "game/card_tables.h"
#include "game/deck_cards.h"

/* The cards that are drawn. rand() is below 32768, so rand() * n / 32768 is a number below n. */
enum { MAIN_CARDS = 40, SIDE_CARDS = 15, FUSION_CARDS = 15, SAME_NAME_LIMIT = 3 };

/* Build the main and side decks from owned cards. Fusion cards have a separate draw. */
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
    /* 1. Gather the owned cards; fusion cards go straight to the fusion deck. */
    for (i = 1; i < (int)total; i++) {
        card = Card_GetId(i);
        if (Card_IsToken(card)) {
            continue;
        }
        if (!Card_GetOwnedCount(card)) {
            continue;
        }
        if (Card_IsFusion(card)) {
            if (deck->fusionCount < FUSION_CARDS) {
                deck->fusion[deck->fusionCount++] = card;
            } else {
                index = (rand() * (FUSION_CARDS + 1)) / 32768;
                if (index < FUSION_CARDS) {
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
    /* 2. Draw MAIN_CARDS: no more copies than owned or allowed, at most 3 of one name. With 20
     * monsters below level 5 and 20 other cards owned, also at most 30 monsters, 4 cards of
     * level 5 or more, and 20 others. */
    while (deck->count < MAIN_CARDS) {
        int candidate, copies;
        u32 q;
        int equivalent;

        index = (rand() * poolSize) / 32768;
        for (;;) {
            candidate = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            length = deck->count;
            for (j = 0; j < length; j++) {
                copies += (candidate == deck->cards[j]);
            }
            if (copies >= Card_GetOwnedCount(candidate)) {
                continue;
            }
            limit = Card_GetDeckLimit(candidate);
            /* After the game is cleared, one forbidden card is let in. */
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->cards[deck->count++] = candidate;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            equivalent = 0;
            for (q = 0; q < deck->count; q++) {
                equivalent += Card_HasSameName(candidate, deck->cards[q]);
            }
            if (equivalent >= SAME_NAME_LIMIT) {
                continue;
            }
            if (lowLevel >= 20 && nonMonsters >= 20) {
                if ((int)Card_GetLevel(candidate) >= 5) {
                    if (monsterPicked >= 30 || highPicked >= 4) {
                        continue;
                    }
                    monsterPicked++;
                    deck->cards[deck->count++] = candidate;
                    highPicked++;
                } else if (Card_IsMonster(candidate)) {
                    if (monsterPicked >= 30) {
                        continue;
                    }
                    monsterPicked++;
                    deck->cards[deck->count++] = candidate;
                } else {
                    if (nonMonstersPicked >= 20) {
                        continue;
                    }
                    nonMonstersPicked++;
                    deck->cards[deck->count++] = candidate;
                }
            } else {
                deck->cards[deck->count++] = candidate;
            }
            break;
        }
    }
    /* 3. Draw up to SIDE_CARDS from what is left, by the same rules without the quotas. */
    for (slot = 0; slot < SIDE_CARDS; slot++) {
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
            copies = 0;         /* now: cards with the same name */
            for (j = 0; j < deck->count; j++) {
                copies += Card_HasSameName(card, deck->cards[j]);
            }
            for (j = 0; j < deck->sideCount; j++) {
                copies += Card_HasSameName(card, deck->side[j]);
            }
            if (copies >= SAME_NAME_LIMIT) {
                continue;
            }
            deck->side[deck->sideCount++] = card;
            break;
        }
    }
    Memory_FreeBlock(pool);
}
