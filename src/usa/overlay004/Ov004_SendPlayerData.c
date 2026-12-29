#include "../game/ov004_core.h"

/* What "Nightmare Troubadour" expects. */
typedef struct {
    u16 command;
    u16 level;
    u16 nameLanguage;
    char name[20];
} OldGamePacket;
#define OLD_GAME_LETTERS 16

/* Tells the other console who plays. */
int Ov004_SendPlayerData(int command) {
    PlayerPacket packet;
    Friend player;
    OldGamePacket oldPacket;
    char name[20];

    if (gOv004_Scene.isOldGame) {
        strncpy(name, gSave.name, OLD_GAME_LETTERS);
        oldPacket.command = command;
        oldPacket.level = gSave.level;
        oldPacket.nameLanguage = gSave.nameLanguage;
        MIi_CpuCopy16(name, oldPacket.name, sizeof(name));
        Wireless_Send(CHANNEL_LIST, &oldPacket, sizeof(oldPacket));
    } else {
        packet.command = command;
        DWC_CreateExchangeToken(&gSave.dwcUserData, &player.key);
        player.level = gSave.level;
        player.wifiLevel = gSave.wifiLevel;
        player.nameLanguage = gSave.nameLanguage;
        strcpy(player.name, gSave.name);
        player.deckNameLanguage = gSave.namedDeck.language;
        strcpy(player.deckName, gSave.namedDeck.name);
        player.looks = gSave.looks;
        player.wins = player.losses = player.draws = 0;
        player.isUsed = 1;
        player.unk4c = 0;
        MI_CpuCopyBytes(&player, packet.friend, sizeof(Friend));
        Wireless_Send(CHANNEL_LIST, &packet, sizeof(packet));
    }
    return 1;
}
