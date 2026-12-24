#include "../game/ov002_duel.h"

struct Obj1074c { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; };
struct State { char pad[0x5a8]; int state; u32 value; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_0221065c(struct Obj1074c *self, int unused1);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
int func_ov002_022315b8(struct Obj1074c *self, int arg1) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.value = data_ov002_022cf08c.players[self->a & 1].handCount;
        func_ov002_0221065c(self, arg1);
        return 0x7f;
    case 0x7f: {
        u32 value = data_ov002_022cf08c.players[self->a & 1].handCount;
        if (value == 0) return 0;
        if (value <= data_ov002_022ce1a8.value) return 0;
        func_ov002_0226aec4(self->a, self->id);
        return 0x7e;
    }
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1] != 0)
            Ov002_QueueMoveCopyHandToDeck(self->a, data_ov002_022cf08c.replyValues[0], 0);
        return 0;
    default: return 0;
    }
}
