#ifndef GAME_CARD_DATA_H_
#define GAME_CARD_DATA_H_

#include "game/types.h"

/* CARD_IntID maps a card number to a row. Row zero is the fallback. The two
 * combat values in each row count tens, with all nine bits set for "?". */
enum { CARD_FIRST_ID = 4000, CARD_STAT_UNKNOWN = 0x1ff };
typedef struct CardRecord {
    u32 id : 13, attack : 9, defence : 9, : 1;
    u32 kind : 4, attribute : 4, level : 4, icon : 3;
    u32 type : 5, rarity : 3, pack : 5, : 4;
} CardRecord;                       /* 8 bytes */

typedef struct {
    int name, text;                 /* byte offsets in separate files */
} TextOffsets;
typedef struct {
    u16 first, second;              /* the second can also select a test in gCardLinkGroupTests */
} CardLink;
typedef struct CardFiles {
    int language;
    char *names;
    union {
        TextOffsets *offsets;
        int *words;
    };
    u16 *sortOrder;
    int *dialogOffsets;
    char *dialog;
    int *gameOffsets;
    char *gameText;
    char pad20[0xc];
    int *textureOffsets;            /* 0x2c: 128-pixel pictures */
    CardRecord *cards;
    u16 *indices;
    CardLink *links;
} CardFiles;                        /* 0x3c bytes */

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
extern int gCardTableLength;

extern u16 Card_GetIndex(int id);
extern u32 Card_GetId(int index);
extern CardRecord *Card_GetData(int id);
extern char *Card_GetName(int id);
extern u32 Card_GetKind(int id);
extern u32 Card_GetAttribute(int id);
extern int Card_GetFrame(int id);

enum { CARD_MARK_OBTAINED = 0, CARD_MARK_NEW = 3 };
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
