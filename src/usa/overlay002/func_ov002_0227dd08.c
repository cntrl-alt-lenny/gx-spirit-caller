#include "../game/ov002_effect.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 pad:8; u16 flip:1; u16 pad2:1; u16 flag:1; u16 pad4:5; u16 value:9; u16 rest:1; };
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 rest:2; u16 x; u16 mode; char tail[12]; };
extern int gOv002_AiState;
extern int gOv002_Battle[];
extern char gOv002_Duel[],gOv002_HandCounts[],gOv002_Duel_DeckCount[],gOv002_Duel_BattlePosition[];
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountMonstersInHand(int idx);
extern int Ov002_CountInHandAtOrAboveLevel(int arg0,int arg1);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_IsCardEffectNegated(struct Self *self);
extern int Ov002_GetCardListArgument(Ov002Effect *self);
/* This caller passes an integer side as the first argument. */
extern int Ov002_CountListableCards(int side,int arg1,int arg2);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect,int player);
extern void Ov002_AiGetMonsterStats(int arg,int a,void *b);
extern int Ov002_AiPrefersDiscard(int id,int flag,int enabled);
extern int Ov002_AiIsMultipleAttackMonster(int val);
extern int Ov002_AiCountEnabledMonstersByTest(int arg0,int (*fn)(int));
extern int Ov002_AiPickEquipTarget(struct Self *,int,int,int);
extern int Ov002_AiPickSlotByScore(int arg0,unsigned int mask,int (*callback)(int,int));
extern int Ov002_AiScoreDefenseMinusAttack(int a,int b);
/* The original caller also passes an unused second argument. */
extern int Ov002_AiUsesMagicalBlast(struct Self *p,int unused);
int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect) {
    struct Self *self = (struct Self *)effect;
    int side = self->side ^ self->flip;
    struct { int data[11]; } buf;
    int i;
    int count;
    int value;
    struct Slot *p;
    char *row;
    int other;
    gOv002_AiState = side;
    switch (self->id) {
    case 0x10d6: return Ov002_CountMonsters(side)>1;
    case 0x12a3: return *(u16 *)(gOv002_Duel_BattlePosition+(self->side&1)*0x868+self->slot*20)==0;
    case 0x1200: return Ov002_CountFittingSlotsOf(effect,1-self->side)>0;
    case 0x13e3: return Ov002_AiPickEquipTarget(self,1-self->side,-1,0)>=0;
    case 0x1657: {
        if (gOv002_Battle[0]!=gOv002_Battle[1]) {
            struct Slot *p=(struct Slot *)(gOv002_Duel+(self->side&1)*0x868+0x30);
            if (self->value != p[self->slot].value*2+p[self->slot].flag) return 1;
            if (self->side==gOv002_Battle[0]) {
                struct Slot *q=(struct Slot *)(gOv002_Duel+(gOv002_Battle[1]&1)*0x868+0x30);
                if (q[gOv002_Battle[8]].id) return 1;
            }
        }
        return 0;
    }
    case 0x14ab: return *(int *)(gOv002_Duel+(self->side&1)*0x868)>=0x1194;
    case 0x19cb:
        if (Ov002_CountActiveCards(0x1398)) return 0;
    case 0x1181: return Ov002_IsCardEffectNegated(self)==0;
    case 0x17e2: return Ov002_CountFittingSlotsOf(effect,1-self->side)>0;
    case 0x18e0: return Ov002_CountSpellsAndTraps(1-side)>0;
    case 0x1593: return ((struct Slot *)(gOv002_Duel+(self->side&1)*0x868+0xf8))->id==0;
    case 0x1333: case 0x1335: case 0x133c: case 0x133e: case 0x133f: case 0x1342: case 0x18f4: case 0x1939:
        if (Ov002_AiCountEnabledMonstersByTest(1-side,Ov002_AiIsMultipleAttackMonster)) return 0;
        return Ov002_CountListableCards(side,self->id,Ov002_GetCardListArgument(effect))>0;
    case 0x1293: case 0x136a: case 0x139d: case 0x152f: case 0x15b6: case 0x1612: case 0x17c5: case 0x17e5: case 0x17e6: case 0x1807: case 0x180b: case 0x180c: case 0x183d: case 0x1867: case 0x1919: case 0x194f: case 0x19c5: case 0x1a1a:
        return Ov002_CountListableCards(side,self->id,Ov002_GetCardListArgument(effect))>0;
    case 0x16cb: case 0x17e3: case 0x1826: case 0x1861: case 0x19d3: case 0x19d4: {

        count=0;
        value=Ov002_GetSlotAttack(self->side,self->slot);
        other=1-side;
        row=gOv002_Duel+(other&1)*0x868;
        p=(struct Slot *)(row+0x30);

        for (i=0;i<=4;i++,p++,row+=20) {
            if (p->id) {
                Ov002_AiGetMonsterStats(other,i,&buf);
                if (value > (*(u16 *)(row+0x36) ? buf.data[6]:buf.data[5])) return 1;
                count++;
            }
        }
        return count==0;
    }
    case 0x1967: {
        struct Id { u32 id:13; };
        unsigned int i=0;
        if (i<*(u32 *)(gOv002_HandCounts+(side&1)*0x868)) {
            do {
                if (Ov002_AiPrefersDiscard(((struct Id *)(gOv002_Duel+(side&1)*0x868+0x120))[i].id,0,0)) return 1;
                i++;
            } while (i<*(u32 *)(gOv002_Duel+(side&1)*0x868+0xc));
        }
        return 0;
    }
    case 0x14c4: case 0x1a97:
        if (Ov002_CountListableCards(side,self->id,Ov002_GetCardListArgument(effect))) return Ov002_CountMonstersInHand(side)<2;
        return 0;
    case 0x1984:
        if (*(u32 *)(gOv002_Duel_DeckCount+(side&1)*0x868)==1) return 1;
        return Ov002_AiUsesMagicalBlast(self,0);
    case 0x16cd: return *(u32 *)(gOv002_Duel_DeckCount+(side&1)*0x868)>=5;
    case 0x175d: return Ov002_AiPickSlotByScore(self->side,Ov002_GetFittingSlotsInCurrentMode((int)self),Ov002_AiScoreDefenseMinusAttack)>=0;
    case 0x1a6d: case 0x1a6e: case 0x1a6f: case 0x1b4c: case 0x1b4d: case 0x1b4e: return 0;
    case 0x1a61:
        if (Ov002_CountInHandAtOrAboveLevel(self->side,5)) return 1;
        return Ov002_CountMonstersInHand(self->side)>=3;
    default: return 1;
    }
}
