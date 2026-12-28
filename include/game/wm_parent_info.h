#ifndef GAME_WM_PARENT_INFO_H
#define GAME_WM_PARENT_INFO_H

typedef union WmParentInfo {
    unsigned short unk0[0x160];
    struct {
        unsigned char pad00[0x3c];
        unsigned short gameInfoLength;     /* 0x3c */
        unsigned char pad3e[6];
        int gameId;             /* 0x44 */
        unsigned char pad48[8];
        unsigned char data[8];             /* 0x50 */
    };
} ParentInfo;

#endif
