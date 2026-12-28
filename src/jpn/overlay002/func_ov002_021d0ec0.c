#include "../game/ov002_duel.h"

struct Ov002Ce950 {
    unsigned short f_0;
    unsigned short f_2;
    unsigned short f_4;
    unsigned short f_6;
    char _pad0[0x80c - 8];
    int f_80c;
    int f_810;
};
extern struct Ov002Ce950 gOv002_CommandQueue;

struct Ov002Cd73c {
    char _pad0[4];
    int f_4;
};
extern struct Ov002Cd73c gOv002_DuelInfo;

extern void Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandShowDuelResult(void) {
    int bit15 = (gOv002_CommandQueue.f_0 & 0x8000) ? 1 : 0;
    int turn = gOv002_CommandQueue.f_2;

    if (gOv002_CommandQueue.f_810 == 0) {
        int rawFlag = gOv002_DuelInfo.f_4;
        int toggled = rawFlag ^ 1;
        int idx;

        if (bit15 == toggled) {
            switch (turn) {
            case 1:
                turn = 2;
                break;
            case 2:
                turn = 1;
                break;
            }
            gOv002_Duel.winner = turn;
            gOv002_Duel.players[0].result = gOv002_CommandQueue.f_4;
            gOv002_Duel.players[1].result = gOv002_CommandQueue.f_6;
        }

        {
            int tableVal;
            if (turn == 2) {
                idx = toggled & 1;
                tableVal = gOv002_Duel.players[idx].result;
            } else {
                idx = rawFlag & 1;
                tableVal = gOv002_Duel.players[idx].result;
            }
            Ov002_StartScreenCommand(2, turn, tableVal, 0);
        }

        gOv002_CommandQueue.f_810 += 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(2) == 0) {
        gOv002_CommandQueue.f_80c = 0;
    }
}
