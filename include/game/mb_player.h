#ifndef GAME_MB_PLAYER_H_
#define GAME_MB_PLAYER_H_

typedef struct MbPlayer {
    unsigned char colour : 4;
    unsigned char number : 4;   /* 0 for the parent */
    unsigned char nameLength;   /* 0x01 */
    unsigned short name[10];    /* 0x02 */
} MbPlayer;                     /* 0x16 bytes */

extern MbPlayer gMbRosterPlayers[];

#endif
