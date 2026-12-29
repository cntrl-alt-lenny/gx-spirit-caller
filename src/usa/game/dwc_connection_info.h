#ifndef GAME_DWC_CONNECTION_INFO_H_
#define GAME_DWC_CONNECTION_INFO_H_

/* The user data a connection carries (Gt2_SetConnectionData). */
typedef struct DwcConnectionInfo {
    unsigned char slot;         /* in the table of connections */
    unsigned char playerId;
    unsigned short unk2;
    int unk4;
} DwcConnectionInfo;            /* 8 bytes */

extern DwcConnectionInfo gDwcConnectionInfos[32];

#endif
