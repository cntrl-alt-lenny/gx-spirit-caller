#include "../game/ov002_command.h"

extern struct {
    u32 pad0;
    Ov002Command command;
    u16 state;
} data_ov002_022cdb88;

extern struct {
    char pad0[0x300];
    u32 flags;
} data_ov002_022cd888;

extern Ov002Command data_ov002_022cdb8c;
extern void func_ov002_0229cc30(void *entry);

/* Link message 7 starts a new command on the receiving console. */
void Ov002_ReceiveCommand(u16 command, u16 a, u16 b, u16 c) {
    data_ov002_022cdb88.command.p = command;
    data_ov002_022cdb88.command.a = a;
    data_ov002_022cdb88.command.b = b;
    data_ov002_022cdb88.command.c = c;
    data_ov002_022cd888.flags |= 4;
    data_ov002_022cdb88.state &= ~0xff;
    func_ov002_0229cc30(&data_ov002_022cdb8c);
}
