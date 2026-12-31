#ifndef GAME_WIRELESS_PARENT_H_
#define GAME_WIRELESS_PARENT_H_

typedef struct {
    unsigned int kind;                       /* ROW_... or the number of a card */
    union {
        unsigned int looks;                  /* LOOKS_... */
        struct { signed char language; signed char unk1; unsigned char name[2]; } oldGame;   /* the name goes on in the next */
    };
    signed char language;
    struct { unsigned char text[0x15]; } name;
} ListRow;                          /* 0x20 bytes */

/* Wh_StartAsChild copies 0xc0 bytes from the scan list. */
typedef struct ParentInfo {
    unsigned short lengthInHalfwords;          /* of the whole (WM_StartConnectEx) */
    unsigned short info;                       /* (guess) from the like layout of WcmBssDesc */
    unsigned char scanKey[12];                 /* compared by Wireless_AddParent */
    char pad10[0x2c];
    unsigned short gameInfoLength;   /* 0x3c */
    char pad3e[6];
    int gameId;                      /* 0x44 */
    char pad48[3];
    unsigned char flags;
    char pad4c[4];
    union {                          /* 0x50 */
        ListRow row;
        unsigned char data[sizeof(ListRow)];
    };
    char pad70[0x50];
} ParentInfo;                        /* 0xc0 bytes */

#endif
