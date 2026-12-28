#ifndef GAME_FRIEND_WATCH_H_
#define GAME_FRIEND_WATCH_H_

typedef struct FriendIntroduction {
    unsigned char nameLanguage;
    char name[0x17];
    unsigned int looks;                      /* LOOKS_... */
} FriendIntroduction;               /* what a console tells its friends */

/* FriendWatch.mode: how the friend's own text comes back. */
enum { FRIEND_WATCH_OFF, FRIEND_WATCH_TEXT, FRIEND_WATCH_DATA };

typedef struct FriendStatus {
    signed char friendIndex;                /* in the friend records */
    unsigned char state;                    /* DWC_PRESENCE_... */
    unsigned char maxPlayers;               /* of a friend who hosts, else 0 */
    unsigned char playerCount;
} FriendStatus;                             /* 4 bytes */

typedef struct FriendDetails {
    union {
        char data[0x100];
        FriendIntroduction text;
    };
    int size;                               /* 0x100: of the data; -1: none */
} FriendDetails;                            /* 0x104 bytes */

typedef struct FriendWatch {
    unsigned char mode;                     /* FRIEND_WATCH_... */
    signed char next;                       /* friend to look at next */
    signed char perFrame;
    signed char count;                      /* 0x03: entries used in status */
    int wait;                               /* 0x04: frames until the next round */
    int interval;                           /* 0x08: wait after each round */
    FriendStatus *status;                   /* 0x0c */
    FriendDetails *details;                 /* 0x10: beside status, or null */
} FriendWatch;                              /* 0x14 bytes */

#endif
