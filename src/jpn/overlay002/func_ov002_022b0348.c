typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { char pad[0x14]; u32 count; u32 other; u32 count2; u16 cards[95]; u16 cards2[21]; } Player;
extern int Duel_IsShadowDuel(void);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_HasSameName(int a, int b);
extern int Card_IsMonster(int x);
extern int Card_IsEffectMonster(int unused0);
extern int Ov002_GetDuelRecord(int arg0);
/* The existing void-pointer thunk declaration conflicts with its integer-ID
 * destination and the result consumed here. This is the assembly interface. */
extern int Ov002_IsDuelBonusCardKnown(int id);
extern char data_ov002_022d008c[];
extern char gSharedState[];
extern char gOv002_DuelInfo[];
extern char gOv002_Duel_FailedDraw[];
extern char gOv002_Duel[];
extern char gOv002_Duel_DeckCount[];
extern char data_ov002_022cd678[];
extern char gOv002_DuelInfo_StartingDecks[];
extern u16 gOv002_DuelBonusCardIds[];
#define S(o) (*(int *)(data_ov002_022d008c + (o)))
#define G(o) (*(int *)(gOv002_DuelInfo + (o)))
#define N(o) (*(u32 *)(gOv002_DuelInfo + (o)))
#define CARD(o,i) ((o)==0xde ? ((Player *)(gOv002_DuelInfo+offset))->cards2[i] : ((Player *)(gOv002_DuelInfo+offset))->cards[i])
#define COUNT(sym) (*(u32 *)((sym) + offset))
#define VAL(sym) (*(int *)((sym) + (G(4)&1)*0x868))
int Ov002_GetDuelBonusCount(int arg)
{
    u32 n, offset;
    switch(arg) {
    case 1: return S(0xd00)==1 ? 0 : S(0xcf0)+1;
    case 4:
        if (Duel_IsShadowDuel() && S(0xd0c)==0 && S(0xd00)!=2) return 1;
        return 0;
    case 5: return S(0xd0c);
    case 3: {
        int result=0;
        int v=*(int *)(gSharedState+0xb88);
        int ok=1;
        if(v!=1 && v!=2) ok=0;
        if(ok) { if(*(int *)(gSharedState+0xb9c)==1) result=1; }
        return result;
        /*
        if(*(int *)(gSharedState+0xb9c)==1) result=1;
        return result; */
    }
    case 8: if(S(0xd08)!=0x1386 && S(0xd08)!=0x1387 && S(0xd08)!=0x1388) break; return 1;
    case 9: if(S(0xd08)!=0x19a3 && S(0xd08)!=0x19a4 && S(0xd08)!=0x19a5) break; return 1;
    case 10: return G(0x228)==3;
    case 11: return G(0x228)==4;
    case 12: return *(int *)(gOv002_Duel_FailedDraw + ((G(4)^1)&1)*0x868);
    case 13: return G(0x228)==7;
    case 14: return G(0x228)==6;
    case 15: return G(0x228)==5;
    case 16: return S(0xd08)==0xfbe;
    case 17: return G(0x228)==8;
    case 18: return S(0xd08)==0x10fd;
    case 19: return (u32)(S(0xcf0)+1)<=5;
    case 22: { int v=VAL(gOv002_Duel); int r=0; if(v>1000) return r; if(v>100) r=1; return r; }
    case 23: return VAL(gOv002_Duel)<=100;
    case 24: if(G(0x228)>=10) return 0; return !Ov002_GetDuelRecord(0x36);
    case 25: return Ov002_GetDuelRecord(0x13)>=20000;
    case 27: { u32 v=VAL(gOv002_Duel_DeckCount); int r=0; if(v>5) return r; if(v) r=1; return r; }
    case 28: return VAL(gOv002_Duel_DeckCount)==0;
    case 29: if(Ov002_GetDuelRecord(0x1f)>=50) return 50; return Ov002_GetDuelRecord(0x1f);
    case 30: if(Ov002_GetDuelRecord(0x21)>=50) return 50; return Ov002_GetDuelRecord(0x21);
    case 31: return !Ov002_GetDuelRecord(0x39);
    case 32: return !Ov002_GetDuelRecord(0x3a);
    case 33: return Ov002_GetDuelRecord(0x23);
    case 34: return Ov002_GetDuelRecord(0x24);
    case 35: return Ov002_GetDuelRecord(0x18);
    case 36: return !Ov002_GetDuelRecord(0x19);
    case 55: return Ov002_GetDuelRecord(0x3b);
    case 38: return Ov002_GetDuelRecord(0);
    case 39: { int v=Ov002_GetDuelRecord(3); if(v>Ov002_GetDuelRecord(1)) return Ov002_GetDuelRecord(3); return Ov002_GetDuelRecord(1); }
    case 40: return Ov002_GetDuelRecord(0x14);
    case 41: return Ov002_GetDuelRecord(6);
    case 45: return Ov002_GetDuelRecord(0xf);
    case 46: return Ov002_GetDuelRecord(0xd);
    case 37: return Ov002_GetDuelRecord(0x25);
    case 47: return Ov002_GetDuelRecord(0x26);
    case 48: return Ov002_GetDuelRecord(0x28);
    case 49: return Ov002_GetDuelRecord(0x29);
    case 50: return Ov002_GetDuelRecord(0x2b);
    case 51: return Ov002_GetDuelRecord(0x34);
    case 52: if(Ov002_GetDuelRecord(0x2e)>=50) return 50; return Ov002_GetDuelRecord(0x2e);
    case 53: return Ov002_GetDuelRecord(0x31);
    case 54: return Ov002_GetDuelRecord(0x32);
    case 21: if(G(0x228)>=10) return 0; return S(0xcec)!=G(4);
    case 42: return Ov002_GetDuelRecord(0x37);
    case 43: if(G(0x228)!=1) return 0; if(Ov002_GetDuelRecord(4)>0 && Ov002_GetDuelRecord(2)==0) return 1; return 0;
    case 44: if(G(0x228)!=1) return 0; if(Ov002_GetDuelRecord(2)>0 && Ov002_GetDuelRecord(4)==0) return 1; return 0;
    case 20: if(G(0x228)!=1) return 0; return Ov002_GetDuelRecord(0x38);
    case 56: return Ov002_GetDuelRecord(0x3c);
    case 57: return Ov002_GetDuelRecord(0x3d);
    case 102: {
        u32 i;
        offset=G(4)*0x108; if(COUNT(data_ov002_022cd678)!=0) return 0;
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { if(Card_IsMonster(CARD(0x20,i))) return 0;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return 1;
    }
    case 103: {
        u32 i; u32 offset; u32 n; int player=G(4); offset=player*0x108;
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { if(Card_GetDeckLimit(CARD(0x20,i))==0) return 0;
        
            player=G(4); offset=player*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        offset=(player^1)*0x108; n=COUNT(gOv002_DuelInfo_StartingDecks);
        for(i=0;i<n;i++) {
            if(Card_GetDeckLimit(CARD(0x20,i))==0) return 1;
            offset=(G(4)^1)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return 0;
    }
    case 104: {
        u32 i; offset=G(4)*0x108;
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { if(Card_GetDeckLimit(CARD(0x20,i))!=3) return 0;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return 1;
    }
    case 105: {
        int i; int id; int j; Player *p; u32 offset; u32 n;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;(u32)i<n;i++) { 
            p=(Player *)(gOv002_DuelInfo+offset); id=p->cards2[i];
            for(j=i+1;(u32)j<n;j++) { if(Card_HasSameName(id,p->cards2[j])) return 0; offset=G(4)*0x108; p=(Player *)(gOv002_DuelInfo+offset); n=p->count2; }
        
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;(u32)i<n;i++) { 
            id=CARD(0x20,i);
            for(j=i+1;(u32)j<n;j++) { if(Card_HasSameName(id,CARD(0x20,j))) return 0; offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count; }
        
        }
        return 1;
    }
    case 106: {
        u32 attr=0; int count=0; u32 i; u16 id;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;i<n;i++) { 
            id=CARD(0xde,i);
            if(Card_IsMonster(id)) {
                if(attr==0) attr=Card_GetType(id);
                else if(attr!=Card_GetType(id)) return 0;
                count++;
            }
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count2;
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { 
            id=CARD(0x20,i);
            if(Card_IsMonster(id)) {
                if(attr==0) attr=Card_GetType(id);
                else if(attr!=Card_GetType(id)) return 0;
                count++;
            }
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return count>=8;
    }
    case 107: {
        u32 attr=0; int count=0; u32 i; u16 id;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;i<n;i++) { 
            id=CARD(0xde,i);
            if(Card_IsMonster(id)) {
                if(attr==0) attr=Card_GetAttribute(id);
                else if(attr!=Card_GetAttribute(id)) return 0;
                count++;
            }
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count2;
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { 
            id=CARD(0x20,i);
            if(Card_IsMonster(id)) {
                if(attr==0) attr=Card_GetAttribute(id);
                else if(attr!=Card_GetAttribute(id)) return 0;
                count++;
            }
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return count>=8;
    }
    case 108: {
        int bits=0; u32 i;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;i<n;i++) { bits |= 1 << Card_GetLevel(CARD(0xde,i));
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count2;
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { bits |= 1 << Card_GetLevel(CARD(0x20,i));
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return (bits>>1)==0xfff;
    }
    case 109: {
        int count=0; u32 i; int v;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;i<n;i++) { 
            v=Card_GetLevel(CARD(0xde,i)); if(v>1) return 0; if(v==1) count++;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count2;
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { 
            v=Card_GetLevel(CARD(0x20,i)); if(v>1) return 0; if(v==1) count++;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return count>=8;
    }
    case 110: {
        u32 i;
        offset=G(4)*0x108; n=COUNT(data_ov002_022cd678); for(i=0;i<n;i++) { if(Card_IsEffectMonster(CARD(0xde,i))) return 0;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count2;
        }
        n=COUNT(gOv002_DuelInfo_StartingDecks); for(i=0;i<n;i++) { if(Card_IsEffectMonster(CARD(0x20,i))) return 0;
        
            offset=G(4)*0x108; n=((Player *)(gOv002_DuelInfo+offset))->count;
        }
        return 1;
    }
    case 26: { int v=VAL(gOv002_Duel); int result=1; if(v!=0x1662 && v!=0x23d) result=0; return result; }
    case 88: return Ov002_GetDuelRecord(0x3e);
    }
    if(arg>=0x3a && arg<=0x65) return Ov002_IsDuelBonusCardKnown(gOv002_DuelBonusCardIds[arg-0x3a]);
    return 0;
}
