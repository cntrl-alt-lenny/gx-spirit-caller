/* game/friend.h: a Wi-Fi friend as saved. Overlay 4 (Wi-Fi) fills the records in, and overlay 16
 * (friend menu) shows them. Save_ReadFriends loads all 60 and Save_WriteFriends saves them. */
#ifndef GAME_FRIEND_H_
#define GAME_FRIEND_H_

#include "types.h"

typedef struct FriendKey { int a, b, c; } FriendKey;  /* the record of the Wi-Fi library */

typedef struct Friend {
    FriendKey key;
    u32 lastMet;                    /* from Save_NextLastMetNumber: higher for who was met later */
    u8 nameLanguage;                /* 0x10 */
    char name[0x15];                /* the code, until the name is known */
    u8 deckNameLanguage;            /* 0x26 */
    char deckName[0x19];
    u16 level;                      /* 0x40: "School Lv." */
    u16 wifiLevel;
    u32 looks;                      /* 0x44: LOOKS_..., 0 until they meet after the code came */
    int isUsed;
    u32 unk4c;                      /* kept with the results when a record is renewed */
    u8 wins, losses, draws;         /* 0x50 */
    u8 unk53;
} Friend;                           /* 0x54 bytes */
#define MAX_FRIENDS 60

#endif /* GAME_FRIEND_H_ */
