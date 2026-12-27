typedef struct {
    char pad[0xb88];
    int mode;
    int unkB8C;
    unsigned int rounds;
    int unkB94;
    int unkB98;
    int result;
    char pad_ba0[0x14];
    int extra;
} DuelState;
typedef struct {
    int unk0;
    int player;
    int unk8;
    int unkC;
    int state;
} RoundState;
extern DuelState gSharedState;
extern RoundState data_ov002_022cd65c;
extern unsigned int data_02104b60[];

void Ov002_RecordDuelResult(int result, int reason) {
    int matchMode = 1;

    if (gSharedState.mode != 1 && gSharedState.mode != 2) {
        matchMode = 0;
    }
    if (matchMode == 0) {
        gSharedState.result = result;
        return;
    }
    switch (result) {
    case 1:
        if (++data_02104b60[data_ov002_022cd65c.player] >= 2 || reason == 8) {
            gSharedState.result = 1;
            return;
        }
        data_ov002_022cd65c.state = 4;
        break;
    case 2:
        if (++data_02104b60[data_ov002_022cd65c.player ^ 1] >= 2 || reason == 8) {
            gSharedState.result = 2;
            return;
        }
        data_ov002_022cd65c.state = 3;
        break;
    default:
        data_ov002_022cd65c.state = 2;
        break;
    }
    if (gSharedState.rounds < 2 && gSharedState.extra != 0) {
        return;
    }
    {
        int difference = data_02104b60[data_ov002_022cd65c.player] -
                data_02104b60[data_ov002_022cd65c.player ^ 1];
        if (difference > 0) {
            gSharedState.result = 1;
            return;
        }
        if (difference < 0) {
            gSharedState.result = 2;
            return;
        }
        if (gSharedState.extra < 0) {
            gSharedState.result = 3;
        }
    }
}
