#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Card { u32 id:13; u32 lo:1; u32 middle:8; u32 hi:8; u32 end:2; };
union Event {
    u32 value;
    struct EventBits {
        u32 copy : 9;
        u32 side : 1;
        u32 yes : 1;
        u32 other : 1;
        u32 kind : 4;
        u32 rest : 16;
    } b;
};


extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Card_IsArchfiend(int id);
extern int Ov002_FindInDeckById(int player,int arg1);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_IsCardProhibited(int a,int b);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
void Ov002_QueueDestroyCardOutsideField(int side, int area, int unused, struct Card *card,
        int opposing) {
 int nonTokenToGrave;
 int id=card->id;
 int owner=card->lo;
 int skipGrave=Ov002_GoesToGrave(card->lo+(card->hi<<1))==0;


 int pending;
 nonTokenToGrave=0;
 if (!skipGrave) nonTokenToGrave=Card_IsToken(id)==0;
 union Event event={0};
 pending=0;
 event.b.copy=card->lo+(card->hi<<1);
 event.b.side=side;
 event.b.yes=1;
 event.b.other=side^opposing;
 event.b.kind=skipGrave ? 15 : 14;

 Ov002_QueueCommand((u16)((side?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_DESTROY_CARD),(u16)area,
         (u16)((u8)event.b.kind|((u8)(opposing&15)<<8)),(u16)event.b.copy);
 switch(id) {
 case 0x106d:
 if(!skipGrave && opposing && area==DECK) pending=1;
 break;
 case 0x1793: case 0x1794: case 0x1799:
 if(!skipGrave && opposing && area==HAND && owner==side) pending=1;
 break;
 case 0x179a: case 0x1828: case 0x1946:
 if(!skipGrave && area==HAND) pending=1;
 break;
 case 0x1653: case 0x1655:
 if(!skipGrave && opposing && owner==side) pending=1;
 break;
 case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x14e9: case 0x163f: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe: case 0x1a8f: case 0x1aba:
 if(!skipGrave) pending=1;
 break;
 case 0x1a62:
 if(!skipGrave) {
 u8 n=(owner==data_ov002_022cf08c.turnPlayer)+1;
 Ov002_AddPlayerEffect(owner,(u16)id,(u16)(1|(n<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 }
 if(id==0x18aa && Ov002_FindInDeckById(side,0x1445)>=0) {
 Ov002_TryTriggerEffect(((side<<31)&0x80000000)|0x3c501445,0,event.value);
 }
 if(nonTokenToGrave && Card_IsMonster(id) && Card_IsArchfiend(id)) {
 int i;
 for(i=0;i<2;i++) {
 if(Ov002_IsCardActiveAt(i,FIELD_SLOT,0x169f)) {
 Ov002_TryTriggerEffect((((u32)i<<31)&0x80000000)|0x3c000000|(((owner!=i)<<24)&0x1000000)|0x2a169f,
         (u16)(data_ov002_022cf08c.players[i&1].slots[FIELD_SLOT].card.player+
         (data_ov002_022cf08c.players[i&1].slots[FIELD_SLOT].card.index<<1)),event.value);
 }
 }
 }
 if(nonTokenToGrave && Card_IsFusion(id)) {
 int i;
 for(i=0;i<2;i++) {
 if(Ov002_IsCardActiveAt(i,FIELD_SLOT,0x187f)) {
 Ov002_TryTriggerEffect((((u32)i<<31)&0x80000000)|0x3c000000|(((owner!=i)<<24)&0x1000000)|0x2a187f,
         (u16)(data_ov002_022cf08c.players[i&1].slots[FIELD_SLOT].card.player+
         (data_ov002_022cf08c.players[i&1].slots[FIELD_SLOT].card.index<<1)),event.value);
 }
 }
 }
 if(Card_GetType(id)==9 && nonTokenToGrave) {
 int i;
 for(i=0;i<=4;i++) {
 if(Ov002_IsCardActiveAt(owner,i,0x1a8d)) Ov002_QueueSetSlotFlag(owner,i,5,1);
 }
 }
 { int allowed=Ov002_IsCardProhibited(id,card->lo+(card->hi<<1))==0;
 switch(id) {
 case 0x14a5:
 if(allowed && nonTokenToGrave) {
 Ov002_QueueCardActivation(owner,GRAVE,card->lo+(card->hi<<1));
 Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x16f9:
 if(allowed && nonTokenToGrave) {
     Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x1466:
 if(side==owner && nonTokenToGrave && opposing) {
     Ov002_AddPlayerEffect(side,(u16)card->id,1,(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x1522:
 if(side==owner && nonTokenToGrave && opposing) {
 int n;
 if(owner==data_ov002_022cf08c.turnPlayer) n=(data_ov002_022cf08c.phase!=0)<<1; else n=1;
 Ov002_AddPlayerEffect(owner,(u16)id,(u16)(1|((u8)(n&15)<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x185c:
 if(nonTokenToGrave) {
 int n;
 if(owner==data_ov002_022cf08c.turnPlayer) n=(data_ov002_022cf08c.phase!=0)<<1; else n=1;
 Ov002_AddPlayerEffect(owner,(u16)id,(u16)(1|((u8)(n&15)<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 }
 }
 if(pending) Ov002_TryTriggerEffect(((owner<<31)&0x80000000)|0x3c4e0000|(u16)id,(u16)(card->lo+(card->hi<<1)),event.value);
 Ov002_RecordEvent(30,event.value);
}
