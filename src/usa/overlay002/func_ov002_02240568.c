#include "../game/ov002_duel.h"

struct S0223f684 { u16 f0; u16 bit0:1; u16 b1_13:13; u16 bit14:1; u16 b15:1; };
struct Command {
    u16 id;
    u16 side:1; u16 slot:5; u16 pad1:10;
    u16 pad2:6; u16 value:9; u16 pad3:1;
};

extern int func_ov002_0223f59c(struct S0223f684 *self, int arg1);
int func_ov002_02240568(struct S0223f684 *self, int arg1) {
    struct Command *cmd = (struct Command *)self;
    Ov002Slot *slot = &data_ov002_022cf08c.players[cmd->side & 1].slots[cmd->slot];
    if (cmd->value != (slot->card.index * 2 + slot->card.player)) return 1;
    return func_ov002_0223f59c(self, arg1);
}
