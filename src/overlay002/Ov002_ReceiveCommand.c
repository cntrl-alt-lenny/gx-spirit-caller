#include "game/ov002_command.h"

extern struct {
    u32 pad0;
    Ov002Command command;
    u16 state;
} data_ov002_022cdc68;

extern struct {
    char pad0[0x300];
    u32 flags;
} data_ov002_022cd968;

extern Ov002Command data_ov002_022cdc6c;
extern void func_ov002_0229cd40(void *entry);

/* Link message 7 starts a new command on the receiving console. */
void Ov002_ReceiveCommand(u16 command, u16 a, u16 b, u16 c) {
    data_ov002_022cdc68.command.p = command;
    data_ov002_022cdc68.command.a = a;
    data_ov002_022cdc68.command.b = b;
    data_ov002_022cdc68.command.c = c;
    data_ov002_022cd968.flags |= 4;
    data_ov002_022cdc68.state &= ~0xff;
    func_ov002_0229cd40(&data_ov002_022cdc6c);
}
