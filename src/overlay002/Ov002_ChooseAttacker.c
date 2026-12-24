extern int Ov002_AskYesNo(int);
extern int func_ov002_021ae5d4(int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int func_ov002_021be2d8(int,int,int);
extern int func_ov002_021be384(int,int,int);
extern int Ov002_CanAttackMonster(int,int,int,int,int);
extern void Ov002_QueueCommand(unsigned short,unsigned short,unsigned short,unsigned short);
extern void Ov002_QueueRemoveSlotEffect(int,int,int,int);
extern void Ov002_QueueSetSlotCounter(int,int,int);
extern void func_ov002_022592b8(int);
extern int func_ov002_0225a0e0(int);
extern int func_ov002_02266220(int);
extern int func_ov002_022662e4(int);
extern int func_ov002_02266358(int);
extern int Ov002_IsLastTurnBattle(void);
extern int func_ov002_02285dd0(void *,void *);
extern int func_ov002_02297c80(void *,int);
extern int func_ov002_0229ade0(int,int,int,int);
extern char gOv002_Battle[];
typedef struct { char pad[0xd2c]; int f_d2c,f_d30,f_d34,f_d38,f_d3c,f_d40,f_d44,f_d48,f_d4c,f_d50,f_d54,f_d58,f_d5c,f_d60,f_d64,f_d68,f_d6c,f_d70,f_d74,f_d78; } Control;
extern Control data_ov002_022d016c;
extern char data_ov002_022cf16c[];
extern int data_ov002_022cd744[];
extern char data_ov002_022cd524[];
#define D(o) (*(int *)(gOv002_Battle+(o)))
#define S(o) (*(int *)(data_ov002_022d016c+(o)))
int Ov002_ChooseAttacker(int player) {
    int i,j,ok,a,b,other,flags;
    char *p;
    D(0)=player;
    switch(data_ov002_022d016c.f_d30) {
    case 0:
        D(8)=0; D(0x14)=0;
        Ov002_QueueCommand((unsigned short)((player ? 0x8000:0)|0x15),0,0,0);
        data_ov002_022d016c.f_d30++; return 0;
    case 1:
        if(Ov002_IsLastTurnBattle()) {
            a=func_ov002_022662e4(player);
            other=1-player;
            b=func_ov002_02266358(other);
            if(a>=0 && b>=0 && func_ov002_021be384(player,a,1) && Ov002_CanAttackMonster(player,a,other,b,1)) {
                D(0x1c)=func_ov002_022662e4(player); D(0x10)=0; D(0xc)=0; return 1;
            }
            data_ov002_022d016c.f_d2c=12; data_ov002_022d016c.f_d30=0; data_ov002_022d016c.f_d34=0; return 0;
        }
        if(Ov002_CountActiveCardsOf(player,0x1a79,-1)) {
            p=data_ov002_022cf16c+(player&1)*0x868;
            for(i=0;i<=4;i++,p+=0x14) {
                if(Ov002_GetSlotCardId(player,i)==0x1a79 && *(int *)(p+0x3c)!=0) {
                    ok=0;
                    if(func_ov002_021be384(player,i,1)) {
                        for(j=0;j<=4;j++) {
                            if(Ov002_CanAttackMonster(player,i,1-player,j,1)) {ok=1;break;}
                        }
                    }
                    if(ok==0) {Ov002_QueueSetSlotCounter(player,i,0);return 0;}
                }
            }
        }
        if(data_ov002_022cd744[player]==1) {
            a=func_ov002_02285dd0(player,func_ov002_0225a0e0(player)==0);
            if(func_ov002_02297c80(player,a)) {data_ov002_022d016c.f_d54=1;return 0;}
            if(a) {D(0x1c)=*(int *)(data_ov002_022cd524+0x200); D(0x10)=0;D(0xc)=0;D(0x18)=0;return 1;}
            data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;
        }
        for(i=0;i<=4;i++) {
            if(func_ov002_021be2d8(player,i,1)) {func_ov002_0229ade0(7,player,i,0);break;}
        }
        func_ov002_022592b8(3);data_ov002_022d016c.f_d30++;return 0;
    case 2:
        if(data_ov002_022d016c.f_d50) {
            if(data_ov002_022d016c.f_d64==0) {
                D(0x1c)=data_ov002_022d016c.f_d74+data_ov002_022d016c.f_d78;D(0x10)=0;D(0xc)=0;D(0x18)=0;
                func_ov002_0229ade0(11,D(0x1c),1-player,-1);return 1;
            }
            data_ov002_022d016c.f_d54=1;data_ov002_022d016c.f_d30--;
        } else {
            if(func_ov002_0225a0e0(player)) {
                if(Ov002_SlotHasEffect(player,11,0x11ed)) {Ov002_AskYesNo(0xdd);data_ov002_022d016c.f_d30++;return 0;}
                switch(data_ov002_022d016c.f_d64-13) {
                case 4:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;
                case 5:
                    if(func_ov002_02266220(player)) {data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=1;return 0;}
                    break;
                }
            }
            data_ov002_022d016c.f_d30++;data_ov002_022d016c.f_d44=0;return 0;
        }
        return 0;
    case 3:
        if(data_ov002_022d016c.f_d44) {data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;}
        flags=8;
        if(func_ov002_0225a0e0(player)) {flags|=16;if(func_ov002_02266220(player)) flags|=32;}
        func_ov002_021ae5d4(flags);data_ov002_022d016c.f_d30++;return 0;
    case 4:
        switch(data_ov002_022d016c.f_d44) {
        case 4:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;Ov002_QueueRemoveSlotEffect(player,11,0x11ed,1);return 0;
        case 5:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=1;return 0;
        default:data_ov002_022d016c.f_d30=1;return 0;
        }
    }
    return 0;
}

