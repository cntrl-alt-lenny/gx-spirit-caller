#ifndef GAME_CONSOLE_SETTINGS_H_
#define GAME_CONSOLE_SETTINGS_H_

typedef struct {
    unsigned char pad00[2];
    unsigned char colour : 4;     /* 0x02: see OwnerInfo */
    unsigned char : 4;
    unsigned char birthday[2];    /* 0x03: sent in this order, month and day not distinguished */
    unsigned char pad05;
    unsigned short nickname[10];  /* 0x06 */
    unsigned char nicknameLength; /* 0x1a */
    unsigned char pad1b;
    unsigned short text[26];      /* 0x1c */
    unsigned char textLength;     /* 0x50 */
    unsigned char pad51[7];
    unsigned short rawX1, rawY1;
    unsigned char screenX1, screenY1;
    unsigned short rawX2, rawY2;
    unsigned char screenX2, screenY2;
    unsigned short language : 3;  /* 0x64 */
    unsigned short : 13;
    unsigned char pad66[0xe];
    unsigned char macAddress[6];
    unsigned short pad7a;
} ConsoleSettings;

#endif /* GAME_CONSOLE_SETTINGS_H_ */
