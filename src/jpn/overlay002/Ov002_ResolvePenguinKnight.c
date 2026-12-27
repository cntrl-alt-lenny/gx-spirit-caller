#include "game/ov002_command_ids.h"

typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 flag : 1;
} Obj;

typedef struct {
    char pad[0x5a8];
    int state;
} Data;

extern Data data_ov002_022ce1a8;
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolvePenguinKnight(Obj *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        Ov002_QueueCommand((self->flag ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_RETURN_GRAVE_TO_DECK,
                1, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->flag);
        return 0;
    }
    return 0;
}
