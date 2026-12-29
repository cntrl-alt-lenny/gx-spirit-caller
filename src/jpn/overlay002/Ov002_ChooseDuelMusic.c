#include "../game/duel_results.h"
#include "../game/ov002_view.h"
#include "../game/scene2d.h"
#include "../game/ov002_duel_info.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_screen.h"

int Ov002_ChooseDuelMusic(void) {
    int leadTrack = 8;
    int track = 13;
    int opponent, bias, player, opponentLead;
    int duelKind = gSharedState.duelType;

    if (duelKind == 2 || DUEL.timeUpTurn != 0xffff) {
        return 12;
    }
    if (duelKind == 3) {
        return 27;
    }
    player = gOv002_DuelInfo.localPlayer;
    opponent = player ^ 1;
    switch (gSharedState_DuelistIds[opponent]) {
    case 0:
        track = gSharedState.random & 7;
        if (track > 5) {
            track += 7;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 69:
    case 70:
    case 75:
        track = 2;
        break;
    case 4:
    case 8:
    case 9:
    case 20:
    case 23:
        track = 13;
        break;
    case 5:
    case 7:
    case 10:
    case 11:
    case 12:
    case 16:
    case 17:
    case 18:
    case 21:
    case 22:
    case 62:
    case 65:
    case 66:
    case 71:
        track = 0;
        break;
    case 6:
    case 13:
    case 14:
    case 15:
    case 19:
    case 67:
    case 68:
    case 74:
        track = 1;
        break;
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        track = 14;
        break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 73:
    case 94:
        track = 4;
        break;
    case 47:
    case 49:
    case 50:
    case 51:
    case 72:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        track = 3;
        leadTrack = 10;
        break;
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
        track = 5;
        leadTrack = 10;
        break;
    case 48:
    case 63:
    case 64:
        track = 6;
        leadTrack = 10;
        break;
    case 61:
    case 95:
        track = 7;
        leadTrack = 10;
        break;
    }
    bias = 0;
    switch (gOv002_DuelScene.music) {
    case 8:
    case 10:
        bias = 1;
        break;
    case 9:
    case 11:
        bias = -1;
        break;
    }
    opponentLead = DUEL.players[opponent & 1].lifePoints - DUEL.players[player & 1].lifePoints;
    if (opponentLead >= 3000 || (opponentLead >= 1000 && bias < 0)) {
        return leadTrack + 1;
    }
    if (opponentLead > -3000) {
        if (opponentLead > -1000 || bias <= 0) {
            return track;
        }
    }
    return leadTrack;
}
