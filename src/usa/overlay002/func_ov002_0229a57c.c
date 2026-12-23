typedef struct {
    char pad[0xb88];
    int mode;
    int field_b8c;
    unsigned int rounds;
    int field_b94;
    int field_b98;
    int result;
    char pad_ba0[0x14];
    int extra;
} DuelState;
typedef struct {
    int field_00;
    int player;
    int field_08;
    int field_0c;
    int state;
} RoundState;
extern DuelState data_02103fcc;
extern RoundState data_ov002_022cd65c;
extern unsigned int data_02104b60[];

void func_ov002_0229a57c(int result, int reason) {
    int active = 1;
    if (data_02103fcc.mode != 1 && data_02103fcc.mode != 2) active = 0;
    if (active == 0) {
        data_02103fcc.result = result;
        return;
    }
    switch (result) {
    case 1:
        if (++data_02104b60[data_ov002_022cd65c.player] >= 2 || reason == 8) {
            data_02103fcc.result = 1;
            return;
        }
        data_ov002_022cd65c.state = 4;
        break;
    case 2:
        if (++data_02104b60[data_ov002_022cd65c.player ^ 1] >= 2 || reason == 8) {
            data_02103fcc.result = 2;
            return;
        }
        data_ov002_022cd65c.state = 3;
        break;
    default:
        data_ov002_022cd65c.state = 2;
        break;
    }
    if (data_02103fcc.rounds < 2 && data_02103fcc.extra != 0) return;
    {
        int difference = data_02104b60[data_ov002_022cd65c.player] - data_02104b60[data_ov002_022cd65c.player ^ 1];
        if (difference > 0) {
            data_02103fcc.result = 1;
            return;
        }
        if (difference < 0) {
            data_02103fcc.result = 2;
            return;
        }
        if (data_02103fcc.extra < 0) data_02103fcc.result = 3;
    }
}

