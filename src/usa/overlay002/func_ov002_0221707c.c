typedef struct { unsigned short id; unsigned short bit : 1; } Self;
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern void Ov002_QueueFlipCardDisplay(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueWait(int arg0);
extern int func_ov002_02213564(void);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_02259204(int arg0);
int func_ov002_0221707c(Self *self) {
    int special = 0;
    int j, i, player;
    if (self->id == 0x184d) special = 1;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (special) Ov002_QueueSetHandOpen(1 - self->bit, 1);
        for (i = 0; i < 2; i++) {
            player = i ^ self->bit;
            for (j = 0; j <= 10; j++) {
                if (func_ov002_02257564((int)self, player, j))
                    Ov002_QueueFlipCardDisplay(player, j, 1);
            }
        }
        if (data_ov002_022cd664[self->bit] == 1)
            Ov002_QueueWait(30);
        else
            func_ov002_02259204((int)func_ov002_02213564);
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            player = i ^ self->bit;
            for (j = 0; j <= 10; j++) {
                if (func_ov002_02257564((int)self, player, j))
                    Ov002_QueueFlipCardDisplay(player, j, 0);
            }
        }
        if (special) Ov002_QueueSetHandOpen(1 - self->bit, 0);
        return 0;
    }
    return 0;
}

