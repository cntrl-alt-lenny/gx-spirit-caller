#include "game/ov002_duel.h"

struct Ov002Ce950 {
    unsigned short f_0;
    unsigned short f_2;
    unsigned short f_4;
    unsigned short f_6;
    char _pad0[0x80c - 8];
    int f_80c;
    int f_810;
};
extern struct Ov002Ce950 data_ov002_022ce950;

struct Ov002Cd73c {
    char _pad0[4];
    int f_4;
    char _pad1[0x228 - 8];
    int f_228;
};
extern struct Ov002Cd73c data_ov002_022cd73c;

extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandShowDuelResult(void) {
    int bit15 = (data_ov002_022ce950.f_0 & 0x8000) ? 1 : 0;
    int turn = data_ov002_022ce950.f_2;

    if (data_ov002_022ce950.f_810 == 0) {
        int rawFlag = data_ov002_022cd73c.f_4;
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
            data_ov002_022cf16c.winner = turn;
            data_ov002_022cf16c.players[0].result = data_ov002_022ce950.f_4;
            data_ov002_022cf16c.players[1].result = data_ov002_022ce950.f_6;
        }

        {
            int tableVal;
            if (turn == 2) {
                idx = toggled & 1;
                tableVal = data_ov002_022cf16c.players[idx].result;
            } else {
                idx = rawFlag & 1;
                tableVal = data_ov002_022cf16c.players[idx].result;
            }
            data_ov002_022cd73c.f_228 = tableVal;
            func_ov002_0229ade0(2, turn, tableVal, 0);
        }

        data_ov002_022ce950.f_810 += 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(2) == 0) {
        data_ov002_022ce950.f_80c = 0;
    }
}
