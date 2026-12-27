#include "../game/ov002_duel.h"

struct RecF2 {
    u16 player : 1;
    u16 field5 : 5;
};

struct RecF4Bit2 {
    u16 _pad : 2;
    u16 bit2 : 1;
};

struct Ce288 {
    char _pad[0x5a8];
    int f5a8;
};

extern struct Ce288 data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_Random(int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);

int Ov002_ResolveGoddessOfWhim(void *arg0_raw) {
    struct RecF4Bit2 *f4 = (struct RecF4Bit2 *)((char *)arg0_raw + 4);
    struct RecF2 *f2 = (struct RecF2 *)((char *)arg0_raw + 2);
    int f5a8;

    if (f4->bit2 != 0) {
        return 0;
    }

    f5a8 = data_ov002_022ce1a8.f5a8;
    if (f5a8 == 0x7e) {
        goto case_7e;
    }
    if (f5a8 == 0x7f) {
        goto case_7f;
    }
    if (f5a8 != 0x80) {
        goto fail;
    }

    {
        int player = f2->player;
        if (data_ov002_022cd664[player] == 1) {
            data_ov002_022cf08c.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    }

case_7f: {
        int player = f2->player;
        int field5 = f2->field5;
        int answer = data_ov002_022cf08c.dialogResult;
        Ov002_RequestCoinToss(player, field5, 1, answer);
        return 0x7e;
    }

case_7e: {
        u16 reply = data_ov002_022cf08c.replyValues[1];
        int player = f2->player;
        int field5 = f2->field5;
        int f0 = *(u16 *)arg0_raw;
        Ov002_QueueAddSlotEffect(player, field5, f0, 2, reply);
        return 0xa;
    }

fail:
    return 0;
}
