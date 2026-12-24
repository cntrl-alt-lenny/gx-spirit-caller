#include "../game/ov002_duel.h"

struct Self { char pad[2]; u16 player:1; u16 rest:15; };
struct State { char pad[0x5d4]; u32 count; char pad2[4]; u8 types[1]; };
struct Entry { u32 id:9; u32 rest:23; };

extern struct State data_ov002_022ce1a8;
extern struct Entry data_ov002_022ce7a4[];

extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int unused0);
extern int Card_IsSpecialSummonOnly(int a);
extern int func_ov002_02281964(int arg0);
extern void func_ov002_0228090c(int player, int *attack, int *defense, int mode);
int Ov002_AiRepliesWithRopeOfLife(struct Self *self) {
    int attack, defense;
    u32 i;
    if (data_ov002_022cf08c.players[self->player & 1].handCount > 2) return 0;
    if (func_ov002_02281964(self->player) == 0) return 0;
    func_ov002_0228090c(1-self->player, &attack, &defense, 1);
    for (i=0; i<data_ov002_022ce1a8.count; i++) {
        if (data_ov002_022ce1a8.types[i] == 0x16) {
            int id=data_ov002_022cf08c.records[data_ov002_022ce7a4[i].id].id;
            if ((int)Card_GetLevel(id)>4) return 1;
            if (Card_IsSpecialSummonOnly(id)!=0) return 1;
            if (Card_GetAttack(id)>0x578 && Card_GetAttack(id)+0x320>=attack) return 1;
        }
    }
    return 0;
}
