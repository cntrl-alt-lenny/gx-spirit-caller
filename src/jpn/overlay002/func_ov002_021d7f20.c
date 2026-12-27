#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct SlotId { u32 id:13; u32 flag13:1; u32 pad:8; u32 val8:8; u32 pad30:2; };
struct State { u16 pad; u16 player:1; u16 rest:15; };
extern int Ov002_GetGravePositionByWord(int player, int id);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueShowHandCard(int player, int copy);
struct PlayerData { u32 value; char rest[0x864]; };

int func_ov002_021d7f20(struct State *self, u32 player, struct SlotId *slot) {
    u32 value;
    u32 other;
    u16 flag;
    u32 different;
    u32 kind;
    u16 p1;
    u16 p2;
    struct PlayerData *entry;
    u32 composite;
    if (Ov002_GetGravePositionByWord(player, (int)slot) != 0) {
        other = 1-player;
        different = self->player == other ? 0 : 1;
        flag = other & 1;
        value = data_ov002_022cf08c.players[flag].handCount;
        kind = Card_IsFusion(slot->id) ? 0xc : 0xb;
        composite = slot->flag13 + (slot->val8 << 1);
        p1 = (u16)(((composite << 22) >> 16) | ((player & 1) | 0x1c));
        p2 = (u16)((flag | ((kind << 27) >> 26)) | ((value << 22) >> 16));
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, p1, p2, different);
        if (Card_IsFusion(slot->id) == 0)
            Ov002_QueueShowHandCard(other, slot->flag13 + (slot->val8 << 1));
        return 1;
    }
    return 0;
}
