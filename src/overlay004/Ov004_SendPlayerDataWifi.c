#include "ov004_wifi_task.h"

/* Tells the other console who plays. */
int Ov004_SendPlayerDataWifi(int command) {
    PlayerPacket packet;
    Friend player;

    packet.command = command;
    DWC_CreateExchangeToken(&data_02105b70, &player.key);
    player.level = data_0210594c->level;
    player.wifiLevel = data_0210594c->wifiLevel;
    player.nameLanguage = gSave.nameLanguage;
    strcpy(player.name, data_02105989);
    player.deckNameLanguage = gSave.deckNameLanguage;
    strcpy(player.deckName, data_02105a4d);
    player.looks = gSave.looks;
    player.wins = player.losses = player.draws = 0;
    player.isUsed = 1;
    player.unk4c = 0;
    func_02094688(&player, packet.friend, sizeof(Friend));
    Link_Send(CHANNEL_MENU, &packet, sizeof(packet));
    return 1;
}
