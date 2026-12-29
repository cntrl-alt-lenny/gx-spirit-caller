#ifndef GAME_DWC_CONSOLE_ID_H
#define GAME_DWC_CONSOLE_ID_H

typedef struct DwcConsoleId {
    unsigned long long userId;      /* 0: the server does not know this console yet */
    unsigned long long newUserId;   /* 0x08: made here, becomes userId after the first login */
    unsigned short passwd;
    unsigned short userIdSeed;
} DwcConsoleId;

#endif
