#ifndef GAME_BUDDY_STATUS_H_
#define GAME_BUDDY_STATUS_H_

typedef struct GpBuddyStatus {
    int profileId;
    int status;                     /* 0x004: DWC_PRESENCE_... */
    char statusText[0x100];         /* 0x008: a host's "/SCM/4/SCN/2/VER/3" */
    char location[0x100];           /* 0x108: the game's own text */
    unsigned int address;
    int port;
} GpBuddyStatus;                    /* 0x210 bytes */

#endif /* GAME_BUDDY_STATUS_H_ */
