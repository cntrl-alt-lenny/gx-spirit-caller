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
        strncpy(name, data_021058a9, OLD_GAME_LETTERS);
        oldPacket.command = command;
        oldPacket.level = data_0210586c->level;
        oldPacket.nameLanguage = gSave.nameLanguage;
        MIi_CpuCopy16(name, oldPacket.name, sizeof(name));
        Wireless_Send(CHANNEL_LIST, &oldPacket, sizeof(oldPacket));
    } else {
        packet.command = command;
        DWC_CreateExchangeToken(&data_02105a90, &player.key);
        player.level = data_0210586c->level;
        player.wifiLevel = data_0210586c->wifiLevel;
        player.nameLanguage = gSave.nameLanguage;
        strcpy(player.name, data_021058a9);
        player.deckNameLanguage = gSave.deckNameLanguage;
        strcpy(player.deckName, data_0210596d);
        player.looks = gSave.looks;
        player.wins = player.losses = player.draws = 0;
        player.isUsed = 1;
        player.unk4c = 0;
        func_02094688(&player, packet.friend, sizeof(Friend));
        Wireless_Send(CHANNEL_LIST, &packet, sizeof(packet));
    }
    return 1;
}
