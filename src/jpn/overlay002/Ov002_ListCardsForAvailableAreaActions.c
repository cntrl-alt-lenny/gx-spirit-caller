#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { int id; int kind; int (*test)(int, int); int (*action)(int, unsigned int); } Entry;
typedef struct { u32 id:13; u32 player:1; u32 rest:18; } Card;
typedef struct { int pad[3]; unsigned count; Card cards[256]; u16 kinds[256]; } Output;
extern Entry data_ov002_022c808c[];
extern char data_ov002_022ce1a8[];

extern Output data_ov002_022cdb98;
extern int Ov002_FindInGrave(int player, int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern u32 Ov002_CountCardsInArea(u32 side, int kind);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);
extern int Ov002_TriggerAreaEffectById(int player, unsigned int cardId);
void Ov002_ListCardsForAvailableAreaActions(int player, int unused, int kind) {
    int list[32];
    int count = 0;
    int blocked = 0;
    unsigned i;
    for (i=0; i<*(u32 *)(data_ov002_022ce1a8+0x5d4); i++) {
        if ((unsigned char)data_ov002_022ce1a8[0x5dc+i]>5) blocked=1;
    }
    for (i=0; i<27; i++) {
        if (kind == data_ov002_022c808c[i].kind) {
            int id=data_ov002_022c808c[i].id;
        if (
            (!blocked || id==0x1aac || id==0x1b2c)) {
            if (data_ov002_022c808c[i].test(player,id)) list[count++]=i;
        }
        }
    }
    if (data_ov002_022cf08c.turnPlayer==player &&
        (data_ov002_022cf08c.phase==2 || data_ov002_022cf08c.phase==4) &&
        !blocked && kind==14) {
        i=data_ov002_022cf08c.players[player&1].slots[PLAYER_EFFECTS].chain;
        if (i) {
            blocked=(((u32)player<<31)&0x80000000)|0x464e0000;
            do {
                Ov002Node *p = &data_ov002_022cf08c.nodes[i];
                i=p->next;
                if (p->kind==1 && p->pair==0x1a04 && p->unk2==0) {
                    int value=p->value;
                    if (Ov002_FindInGrave(player,value)>=0) {
                        if (Ov002_CheckPackedEffectActivation(blocked | (u16)(int)data_ov002_022cf08c.records[value].id, (u16)value,0))
                            list[count++]=-value;
                    }
                }
            } while(i);
        }
    }
    {
        int k;
        for(k=0;k<count;k++) {
            int index=list[k];
            if(index<0) {
                int graveIndex=Ov002_FindInGrave(player,-index);
                data_ov002_022cdb98.cards[data_ov002_022cdb98.count]=*(Card
                        *)Ov002_GetCardWord(player,kind,graveIndex);
                data_ov002_022cdb98.kinds[data_ov002_022cdb98.count]=kind;
                data_ov002_022cdb98.count += data_ov002_022cdb98.count<255;
            } else {
                int id=data_ov002_022c808c[index].id;
                if(data_ov002_022c808c[index].action != Ov002_TriggerAreaEffectById) {
                    int j;
                    for(j=Ov002_CountCardsInArea(player,kind)-1;j>=0;j--) {
                        if(id==Ov002_GetRawCardIdAt(player,kind,j)) {
                            data_ov002_022cdb98.cards[data_ov002_022cdb98.count]=*(Card *)Ov002_GetCardWord(player,kind,j);
                            data_ov002_022cdb98.kinds[data_ov002_022cdb98.count]=kind;
                            data_ov002_022cdb98.count+=data_ov002_022cdb98.count<255;
                        }
                    }
                } else {
                    Card card={0};
                    card.id=id;
                    card.player=player;
                    data_ov002_022cdb98.cards[data_ov002_022cdb98.count]=card;
                    data_ov002_022cdb98.kinds[data_ov002_022cdb98.count]=16;
                    data_ov002_022cdb98.count+=data_ov002_022cdb98.count<255;
                }
            }
        }
    }
}
