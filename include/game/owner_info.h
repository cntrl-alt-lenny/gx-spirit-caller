#ifndef GAME_OWNER_INFO_H_
#define GAME_OWNER_INFO_H_

/* DwcAuth_FormatDeviceFields reads only the first 24 bytes. */
typedef struct OwnerInfo {
    unsigned char language;
    unsigned char colour;         /* 0x01: Ov004_InitMb hands it on as MbPlayer.colour */
    unsigned char birthday[2];    /* 0x02: same order as ConsoleSettings */
    unsigned short nickname[10];   /* 0x04 */
    unsigned short nicknameLength; /* 0x18 */
    unsigned short text[26];       /* 0x1a */
    unsigned short textLength;     /* 0x4e */
} OwnerInfo; /* 0x50 bytes */

extern void OS_GetOwnerInfo(OwnerInfo *out);

#endif /* GAME_OWNER_INFO_H_ */
