#ifndef GAME_CARD_DATA_H_
#define GAME_CARD_DATA_H_

#include "game/card_tables.h"

#include "card_files.h"

typedef struct {
    u16 cardId;
    u16 limit;
} CardDeckLimit;

enum { CARD_LIMIT_COUNT = 98 };
extern const CardDeckLimit gCardDeckLimits[];

/* CARD_IntID maps a card number to a row. Row zero is the fallback. The two
 * combat values in each row count tens, with all nine bits set for "?". */
enum { CARD_FIRST_ID = 4000, CARD_STAT_UNKNOWN = 0x1ff };

typedef struct PackFiles {
    union {
        TextOffsets *offsets;
        int *words;
    };
    char *names, *text;
} PackFiles;

typedef struct {
    u16 number, first;
    u8 count, pad5;
    u8 variants[6];
} MonsterPictureEntry;
typedef struct MonsterPictures {
    MonsterPictureEntry *entries;
} MonsterPictures;

/* The three callers supply their own storage independently. */
typedef struct {
    CardFiles *cards;
    PackFiles *packs;
    MonsterPictures *pictures;
} CardData;
extern CardData gCardData;
/* File offsets first, then the text bytes read at those offsets. */
extern int gTextReadBuffer[0x100];

extern u16 Card_GetIndex(int id);
extern u32 Card_GetId(int index);
extern CardRecord *Card_GetData(int id);
extern char *Card_GetName(int id);
extern u32 Card_GetKind(int id);
extern u32 Card_GetAttribute(int id);
extern int Card_GetFrame(int id);

/* Save.cardMarks, by number of the bit. */
enum {
    CARD_MARK_OBTAINED, CARD_MARK_PICTURE_LOADED, CARD_MARK_DUEL_USE, CARD_MARK_NEW, CARD_MARK_LIST,
    CARD_MARK_PACK, CARD_MARK_PASSWORD, CARD_MARK_OLD_GAME_TRADE
};
extern int Card_HasMark(int id, int bit);
extern void Card_SetMark(int id, int bit, int enabled);
extern void Card_SetObtained(int id, int enabled);
extern int Card_WasObtained(int id);
extern void Card_SetNew(int id, int enabled);
extern u8 Card_GetOwnedCount(int id);
extern void Card_SetOwnedCount(int id, int count);

extern void PackText_Free(void);
extern void MonsterPicture_FreeIndex(void);

#endif /* GAME_CARD_DATA_H_ */
