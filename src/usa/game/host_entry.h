#ifndef GAME_HOST_ENTRY_H_
#define GAME_HOST_ENTRY_H_

/* What SOC_GetHostByName returns. */
typedef struct HostEntry {
    char *name;
    char **aliases;
    unsigned short addressType;
    unsigned short addressLength;
    unsigned int **addresses;           /* 0x0c: ends with a null */
} HostEntry;

extern HostEntry gSocHostEntry;
HostEntry *SOC_GetHostByName(char *name);

#endif
