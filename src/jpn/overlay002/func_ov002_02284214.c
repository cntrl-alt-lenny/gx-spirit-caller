#include "../game/ov002_duel.h"

struct Entry { char pad[0x28]; int value; };

extern char data_ov002_022cd444[], data_ov002_022cd46c[], data_ov002_022cd470[];
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int func_ov002_021c023c(int arg0, int unused1);
extern int func_ov002_0227b28c(int, int);
extern int func_ov002_02283ab8(int player, int arg1, int arg2);
int func_ov002_02284214(int player, int idx, int target, int flag) {
    int direct = target > 4;
    int opponent = 1-player;
    int life;
    if (!((data_ov002_022cf08c.players[player&1].slots[idx].flags >> 6)&1)) {
        switch (Ov002_GetSlotCardId(player,idx)) {
        case 0x1115:
            if (!func_ov002_021c023c(player,idx) || *(int *)(data_ov002_022cd46c+player*0xdc+idx*0x2c) < data_ov002_022cf08c.players[opponent&1].lifePoints) {
                if (flag && data_ov002_022cf08c.players[player&1].lifePoints>4000) return 0;
            }
            break;
        case 0x128f: case 0x12a0:
            if (flag) {
                int i;
                int value = *(int *)(data_ov002_022cd46c+player*0xdc+idx*0x2c);
                int found=0;
                Ov002Slot *slot = data_ov002_022cf08c.players[player&1].slots;
                struct Entry *entry=(struct Entry *)(data_ov002_022cd444+player*0xdc);
                for(i=0;i<5;i++,slot++,entry++) {
                    if(slot->card.id && entry->value < value) found=1;
                }
                if(!found) return 0;
            }
            break;
        case 0x1419: case 0x1566: case 0x15d2: case 0x1912: case 0x1915:
            if(!direct) {
                if(data_ov002_022cf08c.players[opponent&1].slots[target].value) {
                    if(*(int *)(data_ov002_022cd470+opponent*0xdc+target*0x2c)<1900) return 0;
                } else {
                    int v=*(int *)(data_ov002_022cd46c+opponent*0xdc+target*0x2c);
                    if(v>1000 && v<1900) return 0;
                }
            }
            break;
        case 0x13a7:
            if(data_ov002_022cf08c.players[opponent&1].slots[target].value) return 0;
            if(data_ov002_022cf08c.players[player&1].lifePoints<=2000) return 0;
            break;
        case 0x14d7:
            if(data_ov002_022cf08c.players[opponent&1].slots[target].value) return 0;
            break;
        case 0x182d:
            if(direct) return 1;
            break;
        case 0x16bf: return 1;
        }
    }
    life=data_ov002_022cf08c.players[player&1].lifePoints;
    if(life>=300) life=300;
    if(!direct) {
        if(Ov002_GetSlotCardId(opponent,target)==0x148a && data_ov002_022cf08c.players[opponent&1].slots[target].active) {
            int i;
            for(i=0;i<=4;i++) {
                int id=Ov002_GetSlotCardId(opponent,i);
                if(id) {
                    if(!data_ov002_022cf08c.players[opponent&1].slots[i].active || id!=0x148a) return 0;
                }
            }
        }
        if(Ov002_CanChangeBattlePosition(player,idx) && func_ov002_0227b28c(player,idx)==1) {
            int v=func_ov002_02283ab8(opponent,target,1);
            if(*(int *)(data_ov002_022cd46c+player*0xdc+idx*0x2c)+1000<=v) return 0;
        }
    } else {
        char *row=data_ov002_022cd46c+player*0xdc;
        int off=idx*0x2c;
        if(*(int *)(row+off)>=data_ov002_022cf08c.players[opponent&1].lifePoints) return 1;
        switch(Ov002_GetSlotCardId(player,idx)) {
        case 0x1419: case 0x14d6: case 0x1566: case 0x15d2: case 0x1912: case 0x1915: case 0x1993: case 0x1a52: case 0x1a61: case 0x1a78:
            break;
        default:
            if(Ov002_CanChangeBattlePosition(player,idx)) {
                if(*(int *)(row+off)<life || *(int *)(row+off)+1000<=func_ov002_02283ab8(opponent,-1,1)) return 0;
            }
            break;
        }
    }
    return 1;
}
