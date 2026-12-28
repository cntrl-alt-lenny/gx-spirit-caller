#ifndef GAME_CONSOLE_IDS_H_
#define GAME_CONSOLE_IDS_H_

typedef struct ConsoleIds {
    unsigned long long userId;
    unsigned long long newUserId;
    int isValid;
} ConsoleIds;

extern void DWC_Auth_GetId(ConsoleIds *out);

#endif
