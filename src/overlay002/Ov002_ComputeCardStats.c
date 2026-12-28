#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "game/ov002_core.h"

typedef struct { u32 id:13; u32 rest:19; } Entry;
typedef int (*Ov002Callback)(int);
typedef struct { unsigned id:13; unsigned rest:19; u16 target, position, face, effect; int value; unsigned flags; } Slot;
typedef struct { int life; char pad[16]; u32 count; char pad2[24]; Slot cards[11]; char gap[780]; Entry grave[276]; } Player;
#define PLAYER(x) (*(Player *)(gOv002_Duel+((x)&1)*0x868))
#define W(p) (*(int *)(p))
#define U(p) (*(u32 *)(p))
#define H(p) (*(u16 *)(p))
extern char gOv002_Duel[], gOv002_HandCounts[], gOv002_Duel_RemovedCounts[];
extern char gOv002_Duel_SlotActive[], gOv002_SlotEffectChains[], gOv002_Duel_SlotCounter[], gOv002_Duel_SlotFlags[];
extern char data_ov002_022d016c[];
typedef struct { u16 code; u16 kind:4; u16 flag:4; u16 rest:8; u16 value, next; } Effect;
extern Effect gOv002_Duel_EffectNodes[];
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);
extern void Ov002_ComputeBaseCardStats(int side,int slot,Ov002CardStats *out);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_CountFaceUpCards(int arg0);
extern int Ov002_CountOccupiedAttachments(int player,int targetSlot);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_CountMonstersIncludingBattle(int player);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
extern int Ov002_CountFaceUpTraps(int player);
extern int Ov002_GetEquippedSlot(int player,int slot);
extern int Ov002_CountFaceUpMonstersWhere(int player,int (*fn)(int));
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_CountFaceUpMonstersOfAttributeExcept(int player, int attribute, int exceptSlot);
extern int Ov002_IsTrapMonster(int player,int slot);
extern int Ov002_CountInGraveWhere(int player, int (*test)(int id));
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountTrapsInGraveByIcon(int player, int icon);
extern int Ov002_CountTokensOnField(u32 side);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern u32 Ov002_GetSlotAttributeMask(int player, int slot);
extern int Ov002_CountRemovedMonstersExceptValue80(int player);
extern int Card_IsDestinyHero(int id);
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern u32 Ov002_GetStatChangesFromSlots0To9(Ov002CardStats *stats, int sourcePlayer,
        int sourceSlot, int player, int slot);
extern int Card_IsInCard6826Group(int card);
extern int Ov002_CountUnusedInGrave(int side, u32 id);
extern int Card_IsPhantomBeast(int card);
extern u32 Ov002_GetFieldSpellStatChanges(Ov002CardStats *card,int side,int index,int other,
        int slot);
extern int Ov002_GetSlotLinkKind(int player,int slot,int sourcePlayer,int sourceSlot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern u32 Card_GetIcon(int id);
extern u32 Card_GetType(int id);
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_GetSlotTypeExceptSerial(int player,int slot,int exclude);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountEffectiveSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Card_IsAmazoness(int id),Card_IsElementalHero(int id),Card_IsGadget(int id);
void Ov002_ComputeCardStats(int player,int slot,Ov002CardStats *ctx) {
 int equipAttack,equipDefense,attack,auraAttack;
 int defense,auraDefense,fieldAttack,fieldDefense,reverse,locked;
 int mode,active,i,j,link;
 char *flags,*presence;
 Ov002CardStats copy;
 int countMatches;
 Effect *event;
 int kind,pos,value,index;
 u32 otherPlayer;
 ctx->kind=0;ctx->unk08=0;ctx->unk10=0;ctx->baseAttack=0;
 ctx->attack=0;ctx->baseDefense=0;ctx->defense=0;ctx->mask24=0;
 equipAttack=0;equipDefense=0;attack=0;defense=0;auraAttack=0;auraDefense=0;locked=0;ctx->mask28=0;
 ctx->id=Ov002_GetSlotCardId(player,slot);
 if(ctx->id==0)return;
 if(slot>=5)return;
 ctx->kind=Ov002_GetSlotType(player,slot);
 ctx->unk08=Ov002_GetSlotAttributeWithPriority(player,slot,&mode);
 ctx->unk10=Ov002_GetSlotLevel(player,slot);
 ctx->flags=1<<ctx->unk08;
 index=slot*20;
#define off ((player&1)*0x868)
 flags=gOv002_Duel_SlotFlags+off;presence=gOv002_Duel_SlotActive+off;
 active=H(presence+index)&~((U(flags+index)>>6)&1)&~(((U(flags+index)>>1)|(U(flags+index)>>2))&1);
 if(mode==0&&(ctx->id==0x18c7||ctx->id==0x19ef)&&active)ctx->flags|=0x78;
 Ov002_ComputeBaseCardStats(player,slot,ctx);
 ctx->attack=ctx->baseAttack;ctx->defense=ctx->baseDefense;
 if(H(presence+index)==0)return;
 ctx->mask24=Ov002_GetSpellImmunityMask(player,slot);ctx->mask28=Ov002_GetTrapImmunityMask(player,
         slot);
 reverse=Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x1257);
 if(active) {
 switch(ctx->id) {
case 0xfb2:
attack+=Ov002_CountFaceUpCardsOf(player,0x11d0)*500;
break;
case 0x1009:
if((U(flags+index)>>5)&1){attack+=100;defense+=100;}
break;
case 0x1116:
attack+=Ov002_CountMonstersInGrave(player)*100;
break;
case 0x1091:
attack+=Ov002_CountFaceUpMonstersOfType(0,13)*100;attack+=Ov002_CountFaceUpMonstersOfType(1,13)*100;
break;
case 0x1128:
{int n=Ov002_CountFaceUpCards(0xfe4)*300;attack+=n;defense+=n;}
break;
case 0x113d:
attack+=Ov002_CountFaceUpMonstersOfType(0,7)*100;attack+=Ov002_CountFaceUpMonstersOfType(1,7)*100;
break;
case 0x1193:
attack+=Ov002_CountOccupiedAttachments(player,slot)*500;
break;
case 0x11aa:
{int n=W(gOv002_HandCounts+off)*300;attack+=n;defense+=n;}
break;
case 0x11d0:
attack+=Ov002_CountFaceUpCardsOf(player,0xfb2)*500;
break;
case 0x129e:
case 0x154a:
{for(link=0;link<2;link++){int id;for(i=0;i<PLAYER(link).count;i++){id=PLAYER(link).grave[i].id;if(id==0xfc9||id==0x1278||id==0x142d)attack+=300;}}}
break;
case 0x12a0:
attack+=Ov002_CountFaceUpMonstersOfType(0,10)*200;attack+=Ov002_CountFaceUpMonstersOfType(1,10)*200;
break;
case 0x12bb:
ctx->attack=(u16)U(gOv002_Duel_SlotCounter+off+index);ctx->defense=(u16)(U(gOv002_Duel_SlotCounter+off+index)>>16);
break;
case 0x1377:
{int other=1-player;attack+=Ov002_CountInGraveByType(other,1)*500;
attack+=Ov002_CountFaceUpMonstersOfType(other,1)*500;}
break;
case 0x15fc:
for(j=0;j<2;j++){attack+=Ov002_CountInGraveByType(j,1)*500;attack+=Ov002_CountFaceUpMonstersOfType(j,1)*500;}
break;
case 0x1336:
{int n=W(gOv002_HandCounts+off)*400;attack-=n;defense-=n;}
break;
case 0x133d:
if(Ov002_CountMonstersIncludingBattle(1-player)>0)attack-=1000;
break;
case 0x1387:
{int n=W(gOv002_HandCounts+off)*1000;ctx->defense=n;ctx->attack=n;}
break;
case 0x1388:
if((U(flags+index)>>4)&1){int n=W(gOv002_Duel_SlotCounter+off+index);attack+=n;defense+=n;}else{ctx->attack=(u16)U(gOv002_Duel_SlotCounter+off+index);ctx->defense=(u16)(U(gOv002_Duel_SlotCounter+off+index)>>16);}
break;
case 0x13a9:
if(Ov002_CountFaceUpMonstersOfTypeExcept(player,10,slot)==0){ctx->attack=1000;ctx->defense=1000;}
break;
case 0x13ad:
if((U(flags+index)>>5)&1){attack+=500;defense+=500;}
break;
case 0x13e8:
attack-=Ov002_CountMonstersIncludingBattle(1-player)*200;
break;
case 0x1437:
if(Ov002_CountFaceUpTraps(0)!=0||Ov002_CountFaceUpTraps(1)!=0){ctx->attack=3000;ctx->defense=3000;}
break;
case 0x1484:
if(player==W(data_ov002_022d016c+0xcec)&&W(data_ov002_022d016c+0xcf8)==3)attack+=300;
break;
case 0x1486:
if(player!=W(data_ov002_022d016c+0xcec)&&W(data_ov002_022d016c+0xcf8)==3)attack+=300;
break;
case 0x14ec:
attack+=Ov002_CountInGraveByType(player,17)*200;
break;
case 0x14fc:
{int n=Ov002_GetEquippedSlot(player,slot);if(n!=0xffff){Ov002_ComputeCardStats((u8)n,
        (u8)((u16)n>>8),&copy);ctx->attack=copy.attack;locked=1;ctx->defense=copy.defense;}}
break;
case 0x1570:
if(U(gOv002_HandCounts+off)<=1)attack+=400;
break;
case 0x157d:
attack+=Ov002_CountFaceUpMonstersOfTypeExcept(player,1,slot)*500;
break;
case 0x160d:
attack+=Ov002_CountFaceUpMonstersWhere(player,Card_IsAmazoness)*100;
break;
case 0x160f:
attack+=Ov002_CountFaceUpMonstersWhere(player,Card_IsAmazoness)*400;
break;
case 0x1615:
attack+=Ov002_GetSlotSpellCounterCount(player,slot)*200;
break;
case 0x1617:
attack+=Ov002_GetSlotSpellCounterCount(player,slot)*300;
break;
case 0x1651:
attack+=Ov002_CountMonstersIncludingBattle(1-player)*500;
break;
case 0x1654:
case 0x1688:
ctx->attack=W(gOv002_Duel_SlotCounter+off+index);
break;
case 0x16ac:
attack+=Ov002_CountFaceUpMonstersOfTypeExcept(player,7,slot)*500;
attack+=Ov002_CountFaceUpMonstersOfType(1-player,7)*500;
break;
case 0x16c3:
ctx->attack=Ov002_CountMonstersInGrave(player)*300;
break;
case 0x16ca:
ctx->attack=W(gOv002_Duel_RemovedCounts+off)*400;ctx->defense=W(gOv002_Duel_RemovedCounts+off)*400;
break;
case 0x1742:
{char *p=gOv002_Duel+off;if(((Player *)p)->cards[10].id==0x175e){
        int n=W(p)-W(gOv002_Duel+((1-player)&1)*0x868);if(n<0)n=0;attack+=n;defense+=n;}}
break;
case 0x1755:
{ctx->attack=Ov002_CountFaceUpMonstersOfType(1-player,
        3)*1000+Ov002_CountFaceUpMonstersOfTypeExcept(player,3,slot)*1000;ctx->defense=ctx->attack;}
break;
case 0x1789:
if(W(gOv002_HandCounts+off)==0&&Ov002_CountSpellsAndTrapsWithFilters(player,0,0,
        0)==0)attack+=1500;
break;
case 0x17e1:
{attack+=Ov002_CountFaceUpMonstersOfAttribute(1-player,
        4)*1000+Ov002_CountFaceUpMonstersOfAttributeExcept(player,4,slot)*1000;}
break;
case 0x17e3:
case 0x1827:
case 0x1860:
if(Ov002_CountFaceUpMonstersOfAttribute(player,4)!=0||Ov002_CountFaceUpMonstersOfAttribute(1-player,
        4)!=0)attack+=500;
break;
case 0x17eb:
{int n=W(gOv002_HandCounts+off)*400;attack+=n;defense+=n;}
break;
case 0x1809:
if(Ov002_IsTrapMonster(player,slot)!=0&&Ov002_CountFaceUpCardsOf(player,0x1807)!=0&&
        Ov002_CountFaceUpCardsOf(player,0x180b)!=0&&Ov002_CountFaceUpCardsOf(player,
        0x180c)!=0)ctx->attack=3000;
break;
case 0x1817:
attack+=Ov002_GetSlotSpellCounterCount(player,slot)*500;
break;
case 0x17c2:
case 0x1894:
attack+=Ov002_CountInGraveByType(player,1)*300;
break;
case 0x18c3:
{int counts[2]={0,0};for(i=0;i<=4;i++){if(Ov002_GetSlotCardId(player,i)==0x18c3&&((Player
        *)(gOv002_Duel+off))->cards[i].face!=0)counts[((Player *)(gOv002_Duel+
        off))->cards[i].position]++;}if(counts[1]==0)attack+=counts[0]*1000;
if(counts[0]==0)defense+=counts[1]*1000;}
break;
case 0x190f:
if(W(gOv002_HandCounts+off)==0)attack+=1000;
break;
case 0x1943:
case 0x1a00:
attack+=Ov002_CountInGraveWhere(player,Card_IsElementalHero)*300;
break;
case 0x194c:
attack+=Ov002_CountMonsters(1-player)*200;attack-=(Ov002_CountMonsters(player)-1)*500;
break;
case 0x1983:
attack+=Ov002_GetSlotSpellCounterCount(player,slot)*500;
break;
case 0x19a3:
attack+=Ov002_CountTrapsInGraveByIcon(player,4)*1000;
break;
case 0x19be:
{int n=Ov002_CountFaceUpMonstersOfType(1-player,7);
int m=Ov002_CountFaceUpMonstersOfTypeExcept(player,7,slot);attack=(m+n)*100;defense=attack;}
break;
case 0x19c4:
{int n=Ov002_CountTokensOnField(1);int m=Ov002_CountTokensOnField(0);ctx->defense=(m+n)*500;ctx->attack=ctx->defense;}
break;
case 0x19cc:
attack+=Ov002_CountInGrave(player,0x1919)*300;
break;
case 0x19d1:
attack+=Ov002_CountInGrave(player,ctx->id)*500;
break;
case 0x19d3:
if(W(gOv002_Duel_SlotCounter+off+index)&1)attack+=1000;
break;
case 0x19d6:
attack+=Ov002_CountInGrave(player,0x19cb)*500;
break;
case 0x19ef:
{otherPlayer=1-player;countMatches=0;for(i=0;i<=4;i++){if(PLAYER(otherPlayer).cards[i].id!=0&&
        PLAYER(otherPlayer).cards[i].face!=0){u32 mask=Ov002_GetSlotAttributeMask(otherPlayer,i);
if(ctx->flags&mask)countMatches++;}}attack+=countMatches*300;}
break;
case 0x19f5:
attack=W(gOv002_Duel_RemovedCounts+off)*300;defense=attack;
break;
case 0x19f6:
{int n=Ov002_CountRemovedMonstersExceptValue80(1);int m=Ov002_CountRemovedMonstersExceptValue80(0);ctx->defense=(m+n)*100;ctx->attack=ctx->defense;}
break;
case 0x19f7:
{int n=Ov002_CountRemovedMonstersExceptValue80(1);int m=Ov002_CountRemovedMonstersExceptValue80(0);ctx->defense=(m+n)*200;ctx->attack=ctx->defense;}
break;
case 0x19f8:
{int n=Ov002_CountRemovedMonstersExceptValue80(1);int m=Ov002_CountRemovedMonstersExceptValue80(0);ctx->defense=(m+n)*300;ctx->attack=ctx->defense;}
break;
case 0x1a05:
{ctx->attack=0;for(i=0;i<=4;i++){if(i!=slot&&((Player *)(gOv002_Duel+off))->cards[i].id!=0&&
        ((Player *)(gOv002_Duel+off))->cards[i].face!=0&&
        Card_IsDestinyHero(Ov002_GetSlotCardId(player,
        i))!=0)ctx->attack+=Ov002_GetSlotBaseAttack(player,i);}ctx->defense=ctx->attack;}
break;
case 0x1a6f:
{int n=Ov002_CountSpellsAndTraps(0);int m=Ov002_CountSpellsAndTraps(1);attack=(n+m)*400;}
break;
case 0x1a75:
attack=Ov002_CountSpellsAndTraps(1-player)*400;
break;
case 0x1ab1:
attack=Ov002_CountMonstersInGrave(player)*100;
break;
case 0x1b16:
if(Ov002_CountFaceUpMonstersWhere(player,Card_IsGadget)!=0)attack=2000;
break;
case 0x1b4d:
{int a=W(gOv002_Duel+off);int b=W(gOv002_Duel+((1-player)&1)*0x868);
if(b>a)attack=b-a;}
break;
case 0x1b7e:
attack=Ov002_CountFaceUpMonstersOfAttribute(player,6)*500;
break;
 } }
 switch(ctx->id){case 0x1782:if((ctx->mask24&1)<=0){for(i=5;i<=10;
 i++){if(Ov002_IsCardActiveAt(player,i,0x1843)!=0&&Ov002_SlotHasEffect(player,i,
         0x1843)!=0)ctx->attack=3000;}}break;case 0x19ed:locked=1;break;}
 for(i=0;i<2;i++) {
 for(j=0;j<10;j++){if(PLAYER(i).cards[j].id!=0){u32 f=PLAYER(i).cards[j].flags;
 int enabled=PLAYER(i).cards[j].face;enabled&=~((f>>6)&1);if(enabled&~(((f>>1)|(f>>2))&1)){
         u32 n=Ov002_GetStatChangesFromSlots0To9(ctx,i,j,player,slot);auraAttack+=(short)(u16)n;
 auraDefense+=(short)(u16)(n>>16);}}}}
 if(Card_IsInCard6826Group(ctx->id)!=0)auraAttack+=Ov002_CountUnusedInGrave(player,0x1aaa)*300;
 if(Card_IsPhantomBeast(ctx->id)!=0){auraAttack+=Ov002_CountUnusedInGrave(0,0x1b2a)*300;auraAttack+=Ov002_CountUnusedInGrave(1,0x1b2a)*300;}
 fieldDefense=0;fieldAttack=0;
 for(i=0;i<2;i++){if(PLAYER(i).cards[FIELD_SLOT].id!=0){u32 f=PLAYER(i).cards[FIELD_SLOT].flags;
 int enabled=PLAYER(i).cards[FIELD_SLOT].face;enabled&=~((f>>6)&1);
 if((enabled&~(((f>>1)|(f>>2))&1))&&(ctx->mask24&((player!=i)+1))<=0){
         u32 n=Ov002_GetFieldSpellStatChanges(ctx,i,FIELD_SLOT,player,slot);
 fieldAttack+=(short)(u16)n;fieldDefense+=(short)(u16)(n>>16);if(Ov002_GetSlotLinkKind(player,slot,
         i,FIELD_SLOT)==0){auraAttack+=fieldAttack;auraDefense+=fieldDefense;fieldDefense=0;
 fieldAttack=0;}}}}
 link=H(gOv002_SlotEffectChains+off+index);
 while(link!=0){event=&gOv002_Duel_EffectNodes[link];u16 code=event->code;kind=event->kind;value=event->value;int side=(unsigned char)code;pos=(unsigned char)(code>>8);link=event->next;
 switch(kind){case 1:case 2:case 3:case 4:
 switch(code){
case 0x1482:
case 0x1492:
case 0x1520:
case 0x16c4:
case 0x16ce:
case 0x1737:
case 0x17bc:
case 0x1835:
case 0x1882:
case 0x18ca:
case 0x1945:
case 0x1996:
case 0x19a5:
case 0x1a7a:
attack+=event->value;
break;
case 0x1a1c:
case 0x1a32:
attack+=400;
break;
case 0x12f1:
case 0x1397:
case 0x147a:
case 0x1645:
case 0x1704:
case 0x1862:
case 0x1875:
case 0x188f:
case 0x18ae:
case 0x1941:
case 0x1952:
case 0x1a0f:
case 0x1aef:
attack+=500;
break;
case 0x10ac:
case 0x1329:
case 0x154d:
case 0x172b:
attack+=700;
break;
case 0x14a7:
case 0x1a60:
attack+=800;
break;
case 0x1184:
case 0x12ac:
case 0x1507:
case 0x1508:
case 0x164d:
case 0x1690:
case 0x17ed:
case 0x182d:
case 0x1a1d:
case 0x1a61:
attack+=1000;
break;
case 0x17c9:
attack+=3000;
break;
case 0x13ee:
case 0x1446:
case 0x14a6:
case 0x19b4:
attack-=value;
break;
case 0x147d:
attack-=200;
break;
case 0x13cb:
case 0x160e:
case 0x1644:
attack-=500;
break;
case 0x12f2:
defense+=500;
break;
case 0x132a:
defense+=700;
break;
case 0x1330:
defense-=500;
break;
case 0x12cf:
case 0x16e3:
attack+=value;defense+=value;
break;
case 0x1009:
attack+=100;defense+=100;
break;
case 0x1527:
case 0x19f7:
attack+=300;defense+=300;
break;
case 0x19f8:
attack+=500;defense+=500;
break;
case 0x14b9:
attack+=700;defense+=700;
break;
case 0x14d7:
attack+=1000;defense+=1000;
break;
case 0x12d0:
case 0x14be:
attack-=value;defense-=value;
break;
case 0x15a6:
attack-=500;defense-=500;
break;
case 0x167b:
case 0x1763:
case 0x1863:
ctx->defense=value;defense=equipDefense=auraDefense=0;
break;
case 0x1819:
if(value!=0){ctx->attack=3000;attack=0;}
break;
case 0x1840:
ctx->attack=2700;attack=0;
break;
case 0x190e:
ctx->attack=2000;attack=equipAttack=auraAttack=0;
break;
case 0x1aca:
ctx->attack=value;attack=0;{Effect *next=&gOv002_Duel_EffectNodes[event->next];ctx->defense=next->value;link=next->next;}
break;
case 0x10c6:
if(!locked){ctx->defense=(ctx->defense+defense+equipDefense+auraDefense+1)>>1;defense=equipDefense=auraDefense=0;}
break;
case 0x1153:
if(!locked){if(value)ctx->attack=(ctx->attack+attack+equipAttack+auraAttack)*2;else ctx->attack=(ctx->attack+attack+equipAttack+auraAttack+1)>>1;attack=equipAttack=auraAttack=0;}
break;
case 0x1337:
if(!locked)ctx->attack=ctx->baseAttack*2;
break;
case 0x1391:
{int n=(value/2)*10;if(value&1)attack+=n;else if(!locked){ctx->attack=n;attack=equipAttack=auraAttack=0;}}
break;
case 0x1409:
case 0x1445:
if(!locked){int n=value*10;ctx->attack=n;attack=equipAttack=auraAttack=0;}
break;
case 0x14eb:
if(!locked)ctx->attack=(ctx->baseAttack+1)>>1;
break;
case 0x15f8:
if(!locked)ctx->attack=(ctx->baseAttack+1)>>1;
break;
case 0x19ab:
case 0x1a31:
if(!locked){ctx->attack=value;attack=equipAttack=auraAttack=0;}
break;
case 0x13ad:
case 0x13b0:
case 0x13b4:
if(kind==3){attack-=500;defense-=500;}
break;
case 0x13b2:
if(kind==3)attack+=1000;
break;
case 0x153d:
switch(value){case 1:attack+=200;break;case 2:defense+=500;break;}
break;
case 0x17ab:
ctx->attack+=reverse?-1000:1000;ctx->defense+=reverse?-1000:1000;
break;
case 0x17ac:
ctx->attack+=reverse?-2000:2000;ctx->defense+=reverse?-2000:2000;
break;
case 0x1890:
if(value!=1&&W(data_ov002_022d016c+0xcf8)==3)attack+=value;
break;
case 0x18f2:
attack+=(short)value;
break;
case 0x18fe:
if((ctx->mask24&1)<=0)attack+=ctx->baseAttack;
break;
case 0x154c:
attack-=400;
break;
case 0x157b:
attack-=800;
break;
case 0x17b3:
ctx->defense=0;
break;
case 0x192d:
attack+=1500;
break;
} break;
 case 5:if(code==0x13a6){ctx->attack=1000;ctx->defense=1000;}break;
 case 6:case 7:case 8:case 9: {

 if(PLAYER(side).cards[pos].id!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)){
 switch(Ov002_GetSlotCardId(side,pos)){
 case 0xff9:if(ctx->kind==2){auraAttack+=200;auraDefense+=200;}break;
 case 0x1243:if((ctx->mask28&2)<=0)auraAttack-=700;break;
 case 0x13f9:if((ctx->mask28&2)<=0){ctx->attack=0;attack=equipAttack=auraAttack=0;}break;
 case 0x175d:
 if(!locked&&(ctx->mask24&1)<=0){Effect *a=&gOv002_Duel_EffectNodes[event->next];Effect *b=&gOv002_Duel_EffectNodes[a->next];if(a->code==0x175d&&b->code==0x175d){ctx->attack=a->value;attack=equipAttack=auraAttack=0;ctx->defense=b->value;defense=equipDefense=auraDefense=0;}}break;
 case 0x180f:if((ctx->mask28&((player!=side)+1))<=0)auraAttack-=Ov002_GetSlotCounterBelowLimit(side,
         pos)*500;break;
 case 0x1843:if(player==side&&(ctx->mask24&((player!=side)+1))<=0){ctx->attack=3000;attack=0;}break;
 case 0x184b:if((ctx->mask28&((player!=side)+1))<=0)auraAttack+=500;break;
 case 0x18d3:if((ctx->mask24&1)<=0){int i,count=0;int all=1;for(i=0;i<=4;i++){if(PLAYER(side).cards[i].id!=0){count++;if(PLAYER(side).cards[i].position==0)all=0;}}if(count>=2&&all)auraDefense+=700;}break;
 case 0x1a7c:if((ctx->mask24&((player!=side)+1))<=0&&event->flag!=0)auraAttack+=value;break;
 }
 if(Card_GetIcon(PLAYER(side).cards[pos].id)==2){auraAttack+=fieldAttack;auraDefense+=fieldDefense;fieldAttack=fieldDefense=0;}
 } } break;
 case 10:case 11:{
 int id=PLAYER(side).cards[pos].id;
 if(id!=0&&PLAYER(side).cards[pos].face!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)){
 switch(Card_GetType(id)){
 case 23:if((ctx->mask28&((player!=side)+1))<=0)break;continue;
 default:if((ctx->mask24&((player!=side)+1))<=0)break;continue;
 }
 switch(id){
case 0x1496:
case 0x165c:
case 0x193a:
equipAttack+=300;
break;
case 0x10dd:
case 0x10e3:
case 0x1231:
case 0x14ed:
case 0x1514:
case 0x165e:
case 0x165f:
case 0x19b0:
case 0x1a69:
equipAttack+=500;
break;
case 0x10d8:
case 0x10e7:
case 0x1234:
case 0x1242:
case 0x1392:
case 0x1467:
case 0x16cc:
equipAttack+=700;
break;
case 0x13f6:
case 0x150c:
case 0x1989:
case 0x19d8:
equipAttack+=800;
break;
case 0x10d6:
equipAttack+=1000;
break;
case 0x143c:
equipAttack+=PLAYER(side).cards[pos].value;
break;
case 0x10df:
equipDefense+=800;
break;
case 0x10d3:
case 0x10d5:
case 0x10d7:
case 0x10da:
case 0x10dc:
case 0x10de:
case 0x10e1:
case 0x10e2:
case 0x10e5:
case 0x10e8:
case 0x10e9:
case 0x10eb:
case 0x10ec:
case 0x10ed:
case 0x10ee:
case 0x1238:
equipAttack+=300;equipDefense+=300;
break;
case 0x10e0:
equipAttack+=700;equipDefense+=700;
break;
case 0x17fa:
case 0x17fb:
equipAttack+=1500;equipDefense+=1500;
break;
case 0x13e3:
case 0x1661:
equipAttack-=500;
break;
case 0x10d4:
case 0x10d9:
case 0x10db:
case 0x10ea:
case 0x12ee:
case 0x12ef:
equipAttack+=400;equipDefense-=200;
break;
case 0x13f4:
equipAttack+=1000;equipDefense-=1000;
break;
case 0x1237:
if(!locked){if(PLAYER(side).life<PLAYER(1-side).life)ctx->attack=ctx->baseAttack*2;if(PLAYER(side).life>PLAYER(1-side).life)ctx->attack=(ctx->baseAttack+1)>>1;}
break;
case 0x12c6:
if(ctx->kind==7){switch(PLAYER(side).cards[pos].value){case 1:equipAttack+=700;break;case 2:equipDefense+=700;break;}}
break;
case 0x130d:
if(ctx->kind!=7)equipAttack-=Ov002_GetSlotCounterBelowLimit(side,pos)*300;
break;
case 0x131a:
equipAttack+=700-Ov002_GetSlotCounterBelowLimit(side,pos)*200;
break;
case 0x145c:
equipAttack+=Ov002_CountMonstersWithFilters(side,1,0)*800;equipDefense+=Ov002_CountMonstersWithFilters(side,1,0)*800;
break;
case 0x145d:
equipAttack+=Ov002_CountSpellsAndTraps(side)*500;equipDefense+=Ov002_CountSpellsAndTraps(side)*500;
break;
case 0x149f:
if(Ov002_GetSlotTypeExceptSerial(player,slot,PLAYER(side).cards[pos].target)==15){equipAttack+=500;
equipDefense+=500;}
break;
case 0x17a0:
equipAttack+=PLAYER(side).cards[pos].value*1000;
break;
case 0x1959:
equipAttack+=Ov002_CountOtherFaceUpMonstersWithSameId(player,slot)*800;
break;
case 0x15b0:
case 0x15ce:
case 0x194b:
if(kind==11){equipAttack+=400;equipDefense+=400;}
break;
case 0x15b3:
if(kind==11){equipAttack+=600;equipDefense+=600;}
break;
case 0x15cf:
if(kind==11){equipAttack+=900;equipDefense+=900;}
break;
case 0x15d1:
case 0x1825:
if(kind==11){equipAttack+=500;equipDefense+=500;}
break;
case 0x1620:
equipAttack+=3000;
break;
case 0x1917:
if(kind==11)equipAttack+=2500;
break;
case 0x1309:
equipAttack+=500;equipDefense+=500;
break;
case 0x1318:
equipAttack-=500;equipDefense-=500;
break;
case 0x1625:
equipAttack+=400;
break;
case 0x165d:
equipAttack-=1000;
break;
case 0x1660:
equipDefense+=500;
break;
case 0x1842:
equipAttack-=300;
break;
case 0x1aba:
equipAttack+=600;
break;
}
 }
 if(ctx->id==PETIT_MOTH&&PLAYER(side).cards[pos].id==0x0fee){ctx->attack=0;ctx->defense=2000;}
 }break;
 case 13:
 switch(ctx->id){case 0x1281:case 0x1284:{

 if(PLAYER(side).cards[pos].face!=0){int id=PLAYER(side).cards[pos].id;switch(id){
 case 0x1472:ctx->attack=1600;ctx->defense=1800;break;
 case 0x1636:ctx->attack=0;ctx->defense=3000;break;
 case 0x172f:ctx->attack=1800;ctx->defense=500;break;
 case 0x1809:ctx->attack=0;ctx->defense=2000;break;
 default:ctx->attack=Card_GetAttack(id);ctx->defense=Card_GetDefence(id);break;
 }}else{ctx->attack=0;ctx->defense=0;}
 attack=0;defense=0;
 }break;
 case 0x1aae:case 0x1aaf:case 0x1ab0:case 0x1ab1:
 equipAttack+=Card_GetAttack(PLAYER(side).cards[pos].id);break;
 }break;
 case 12:{
 if(PLAYER(side).cards[pos].id!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)&&
         (ctx->mask24&((player!=side)+1))<=0)equipAttack+=200;
 }break;
 }
 }
 if(!locked){
 if(reverse){ctx->attack-=attack+equipAttack+auraAttack;ctx->defense-=defense+equipDefense+auraDefense;}
 else{ctx->attack+=attack+equipAttack+auraAttack;ctx->defense+=defense+equipDefense+auraDefense;}
 if(Ov002_CountActiveCards(0x1951)!=0&&(ctx->kind==4||(ctx->flags&16)))ctx->attack=0;
 if(Ov002_IsCardActiveAt(player,slot,0x1955)!=0&&
         Ov002_CountMonstersIncludingBattle(1-player)==2)ctx->attack*=2;
 {int n=Ov002_CountEffectiveSlotLinksById(player,slot,0x1381);for(i=0;i<n;
 i++)ctx->attack=(ctx->attack+1)>>1;}
 {int i,n=Ov002_CountActiveCardsOf(1-player,0x1905,-1);n+=Ov002_CountActiveCardsOf(player,0x1905,
         slot);for(i=0;i<n;i++){ctx->attack=(ctx->attack+1)>>1;ctx->defense=(ctx->defense+1)>>1;}}
 }
 if(ctx->attack<0)ctx->attack=0;
 if(ctx->defense<0)ctx->defense=0;
}
