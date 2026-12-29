#include "ov004_wifi_task.h"

/* Tells the other console who plays. */
int Ov004_SendPlayerDataWifi(int command) {
    PlayerPacket packet;
    Friend player;

    packet.command = command;
    DWC_CreateExchangeToken(&gSave_DwcUserData, &player.key);
    player.level = data_0210594c->level;
    player.wifiLevel = data_0210594c->wifiLevel;
    player.nameLanguage = gSave.nameLanguage;
    strcpy(player.name, gSave_Name);
    player.deckNameLanguage = gSave.deckNameLanguage;
    strcpy(player.deckName, gSave_DeckName);
    player.looks = gSave.looks;
    player.wins = player.losses = player.draws = 0;
    player.isUsed = 1;
    player.unk4c = 0;
    MI_CpuCopyBytes(&player, packet.friend, sizeof(Friend));
    Link_Send(CHANNEL_MENU, &packet, sizeof(packet));
    return 1;
}
