#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned int u32;
struct State { int first[2], second[2], third[2]; int flag, field7, field8, field9, field10, field11; };
extern unsigned char data_ov002_022cf16c[], data_ov002_022d016c[];
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_CountActiveCards(int id);
extern int func_ov002_021bb7b0(int arg0);
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_IsSlotProhibited(int,int);
extern int Ov002_CountSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
void Ov002_CollectEffectNegationFlags(struct State *s) {
    int player, slot, minimum, offset;
    unsigned char *row;
    int other, selected, id;
    s->flag=0;
    s->first[0]=Ov002_SlotHasEffectValue(0,PLAYER_EFFECTS,0x1679,2)|Ov002_SlotHasEffect(1,
            PLAYER_EFFECTS,0x1840);
    s->first[1]=Ov002_SlotHasEffectValue(1,PLAYER_EFFECTS,0x1679,2)|Ov002_SlotHasEffect(0,
            PLAYER_EFFECTS,0x1840);
    s->second[0]=Ov002_SlotHasEffectValue(0,PLAYER_EFFECTS,0x1679,2);
    s->second[1]=Ov002_SlotHasEffectValue(1,PLAYER_EFFECTS,0x1679,2);
    s->third[0]=Ov002_SlotHasEffectValue(0,PLAYER_EFFECTS,0x1679,1);
    s->third[1]=Ov002_SlotHasEffectValue(1,PLAYER_EFFECTS,0x1679,1);
    s->field7=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x1351);
    s->field8=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x1350);
    s->field9=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x134f);
    s->field10=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x134e);
    s->field11=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x12bf);
    if (Ov002_CountActiveCards(0x166c)) {
        int v=func_ov002_021bb7b0(0x166c);
        if (!s->third[0]) s->third[0]=v;
        if (!s->third[1]) s->third[1]=v;
    }
    minimum=0;
    for (player=0,offset=0; player<2; player++,offset+=16) {
        row=data_ov002_022cf16c+(player&1)*0x868;
        other=1-player;
        for(slot=0;slot<=4;slot++,row+=20) {
            if (Ov002_GetSlotCardId(player,slot)==0x1955 && *(u16 *)(row+0x38) && !(((*(u32 *)(row+0x40)>>1)|(*(u32 *)(row+0x40)>>2))&1) && !(*(u32 *)(data_ov002_022d016c+0xd4)&(1<<(slot+offset))) && !(s->field11 && *(u16 *)(row+0x36)) && !Ov002_IsSlotProhibited(player,slot) && !Ov002_CountSlotLinksById(player,slot,0x1a6d) && Ov002_CountMonsters(other)==3) {
                if (!minimum || minimum>*(u16 *)(row+0x34)) { minimum=*(u16 *)(row+0x34); selected=other; }
            }
        }
    }
    if (minimum) {
        if (!s->third[selected] || s->third[selected]>minimum) {
            s->third[selected]=1; s->second[selected]=1; s->first[selected]=1;
        }
    }
    {
    int offset2;
    unsigned char *row2;
    int player2;
    for(player2=0,offset2=0;player2<2;player2++,offset2+=16) {
        if (s->third[player2]) continue;
        row2=data_ov002_022cf16c+(player2&1)*0x868;
        other=1-player2;
        for(slot=0;slot<=4;row2+=20,slot++) {
            id=Ov002_GetSlotCardId(player2,slot);
            if (id && *(u16 *)(row2+0x38) && !(((*(u32 *)(row2+0x40)>>1)|(*(u32 *)(row2+0x40)>>2))&1) && !(*(u32 *)(data_ov002_022d016c+0xd4)&(1<<(slot+offset2))) && !(s->field11 && *(u16 *)(row2+0x36)) && !Ov002_IsSlotProhibited(player2,slot) && !Ov002_CountSlotLinksById(player2,slot,0x1a6d) && !Ov002_SlotHasEffect(player2,slot,0x1944)) {
                switch(id) {
                case 0x1296:
                    if(Ov002_CountEnabledSlotLinksById(player2,slot,0x12d3)) s->first[other]=1;
                    else { s->first[1]=1; s->first[0]=1; }
                    break;
                case 0x14da: s->flag=1; break;
                case 0x15da:
                case 0x1816: s->second[1]=1; s->second[0]=1; break;
                case 0x19c6: s->field8=1; s->field7=1; break;
                }
            }
        }
    }
    }
    if (!s->field8) {
        for(player=0;player<2;player++) {
            if (!s->second[player] && Ov002_CountActiveCardsOf(player,0x1760,-1)) { s->first[1]=1; s->first[0]=1; }
        }
    }
    if(s->field7) return;
    for(player=0;player<2;player++) {
        if(!s->first[player] && Ov002_CountFaceUpCardsOf(player,0x1302)) {
            if(!s->first[0]) s->first[0]=2;
            if(!s->first[1]) s->first[1]=2;
        }
    }
    for(player=0;player<2;player++) {
        if(!s->first[player]) {
            if(Ov002_CountFaceUpCardsOf(player,0x1360)) {s->second[1]=1;s->second[0]=1;}
            if(Ov002_CountFaceUpCardsOf(player,0x1765)) {s->second[1]=1;s->second[0]=1;}
            if(Ov002_CountFaceUpCardsOf(player,0x1495)) s->field10=1;
            if(Ov002_CountFaceUpCardsOf(player,0x148e)) s->flag=1;
        }
    }
}



