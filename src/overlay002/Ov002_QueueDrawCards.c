typedef unsigned int u32;
typedef unsigned short u16;
struct E { u32 id:13; u32 low:1; u32 middle:8; u32 high:8; u32 end:2; };
struct Flags { u32 index:9; u32 player:1; u32 reason:1; u32 rest:21; };
struct G { char pad[0xcec]; int player; int other[2]; int enabled; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern char data_ov002_022cf180[];
extern struct G data_ov002_022d016c;
extern unsigned int Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffect(int a,int b,int c);
extern int Ov002_SlotHasEffectValue(int a,int b,int c,int d);
extern int func_ov002_021b40dc(int a,int b,int c,int d);
extern int Ov002_IsCardActiveAt(int a,int b,int c);
extern int Ov002_CountActiveMonstersOfIncludingBattle(int a,int b);
extern void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueUpdateEffectNodeToClear(int a,int b,int c,int d);
extern void Ov002_QueueShowActiveCardEffects(int a,int b);
extern void Ov002_QueueShowCardEffect(int a,int b);
extern void Ov002_QueueSendCardId(int a,int b);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_QueueShowHandCard(int a,int b);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void Ov002_QueueSetSlotFlag(int a,int b,int c,int d);
extern int func_ov002_021e30b4(int a,int b,int c);
extern int func_ov002_021fbf30(int a);
extern void func_ov002_02244fe4(int a,u32 b);
extern void func_ov002_022538bc(int a,int b,int c);
#define INDEX(p) ((p)->low + ((p)->high << 1))
int Ov002_QueueDrawCards(int player, int count, int reason) {
    int a,b,special,any,overflow;
    unsigned long offset;
    u32 other;
    int i;
    int id;
    struct E *p;
    struct Flags flags, flags2;
    a=Ov002_SlotHasEffect(player,11,0x123b);
    b=Ov002_SlotHasEffect(player,11,0x188c);
    offset=Ov002_SlotHasEffect(player,11,0x18d5);
    special=reason==0x1209 ? 1:0;
    any=offset | (b | (special | a));
    offset=(player&1)*0x868;
    overflow=(u32)count > *(u32 *)(data_ov002_022cf17c+offset) ? 1:0;
    if(count<=0) return 0;
    if(data_ov002_022d016c.enabled!=0) {
        other=1-player;
        if(Ov002_CountActiveMonstersOfIncludingBattle(other,0x178b)!=0) {
            Ov002_QueueShowActiveCardEffects(other,0x178b);
            return 0;
        }
    } else if(player==data_ov002_022d016c.player) {
        if(func_ov002_021b40dc(player,11,0x1885,0)!=0) {
            Ov002_QueueShowCardEffect(1-player,0x1885);
            return 0;
        }
    }
    func_ov002_021e2b3c();
    i=0;
    if(count>0) {
    p=(struct E *)(data_ov002_022cf16c+offset+0x260);
    do {
        int packed=player?0x8000:0;
        int flag=reason?1:0;
        packed |= 0x55;
        Ov002_QueueCommand((u16)packed,(u16)flag,1,0);
        if(!overflow) {
            flags.player=player;
            flags.reason=reason!=0;
            flags.index=INDEX(p);
            func_ov002_02244fe4(0x19,*(u32 *)&flags);
            if(any) {
                id=p->id;
                Ov002_QueueSendCardId(player,id);
                Ov002_QueueShowHandCard(player,INDEX(p));
                if(a && Card_IsMonster(id) && Card_GetAttack(id)>=0x5dc)
                    Ov002_AddPlayerEffect(player,0x123b,2,(u16)INDEX(p));
                if(b && Card_IsMonster(id) && Card_GetAttackOrUnknown(id)<=0x5dc) {
                    if(!Ov002_SlotHasEffectValue(player,11,0x12a1,INDEX(p)))
                        Ov002_AddPlayerEffect(player,0x188c,2,(u16)INDEX(p));
                }
                if(special && Card_GetType(id)==0x16)
                    Ov002_AddPlayerEffect(player,0x1209,2,(u16)INDEX(p));
            }
            switch(p->id) {
            case 0x12a1:
                if(Ov002_SlotHasEffectValue(player,11,0x12a1,INDEX(p))) {
                    if(!func_ov002_021e30b4((((u32)player<<31)&0x80000000)|0x2500000|0x30000000|(u16)p->id,(u16)INDEX(p),*(u32 *)&flags))
                        Ov002_QueueUpdateEffectNodeToClear(player,11,0x12a1,INDEX(p));
                }
                break;
            case 0x17cc:
                if(reason) func_ov002_021e30b4((((u32)player<<31)&0x80000000)|0x500000|(u16)p->id,(u16)INDEX(p),0);
                break;
            }
        }
        p++; i++;
    } while(i<count);
    }
    func_ov002_021e2c5c();
    if(overflow) return 0;
    func_ov002_022538bc(player,0x1405,1);
    other=1-player;
    {
        struct E *q;
        u32 command;
        int k;
        q=(struct E *)(data_ov002_022cf16c+(other&1)*0x868+0x94);
        command=(((u32)other<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=5;k<10;k++,q=(struct E *)((char *)q+0x14)) {
            if(Ov002_IsCardActiveAt(other,k,0x1353)) {
                flags2.player=player;
                flags2.reason=1;
                flags2.index=0;
                u32 packed=command|((u32)((unsigned long long)k<<16)&0x1f0000);
                func_ov002_021e30b4(packed|(u16)q->id,(u16)INDEX(q),*(u32 *)&flags2);
            }
        }
    }
    if(reason) {
        int amount;
        int k;
        struct E *r;
        char *q;
        int side=0;
        amount=count<<(player*8);
        for(;side<2;side++) {
            r=(struct E *)(data_ov002_022cf16c+(side&1)*0x868+0x94);
            q=data_ov002_022cf16c+(side&1)*0x868+0x64;
            for(k=5;k<10;r=(struct E *)((char *)r+0x14),q+=0x14,k++) {
                if(r->id==0x1802 && *(u16 *)(q+0x38)!=0 && !((*(u32 *)(q+0x40)>>1 | *(u32 *)(q+0x40)>>2)&1))
                    Ov002_QueueAddSlotEffect(side,k,0x1802,1,(u16)amount);
            }
        }
    }
    if(!reason && Ov002_SlotHasEffect(player,11,0x1911)) {
        struct E *r;
        u32 command;
        int k;
        r=(struct E *)(data_ov002_022cf16c+offset+0x30);
        command=(((u32)player<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=0;k<=4;k++,r=(struct E *)((char *)r+0x14)) {
            if(Ov002_IsCardActiveAt(player,k,0x1911))
                func_ov002_021e30b4(command|((u32)((unsigned long long)k<<16)&0x1f0000)|0x1911,(u16)INDEX(r),0);
        }
    }
    if(data_ov002_022d016c.enabled==0 && data_ov002_022d016c.player==player) {
        char *q;
        struct E *r;
        u32 command;
        char *localbase;
        int k;
        localbase=data_ov002_022cf16c+offset;
        any=(((u32)player<<31)&0x80000000);
        {
            q=localbase+0x64;
            r=(struct E *)(localbase+0x94);
            command=any|0x200000;
            for(k=5;k<10;k++,q+=0x14,r=(struct E *)((char *)r+0x14)) {
                if(Ov002_IsCardActiveAt(player,k,0x16cd) && !((*(u32 *)(q+0x40)>>5)&1)) {
                    if(func_ov002_021e30b4(command|((u32)((unsigned long long)k<<16)&0x1f0000)|0x16cd,(u16)INDEX(r),0))
                        Ov002_QueueSetSlotFlag(player,k,5,1);
                }
            }
        }
        {
            int index;
            struct E *t;
            u32 cmd;
            player=0;
            if((u32)player<*(u32 *)(data_ov002_022cf180+offset)) {
                t=(struct E *)(localbase+0x418);
                cmd=any|0x4e1a61;
                do {
                    index=INDEX(t);
                    if(t->id==0x1a61 && !((*(u32 *)t<<10)>>31) && !func_ov002_021fbf30(index))
                        func_ov002_021e30b4(cmd,(u16)index,0);
                    player++; t++;
                } while((u32)player<*(u32 *)(localbase+0x14));
            }
        }
    }
    for(i=0;i<=4;i++) {
        if(Ov002_IsCardActiveAt(other,i,0x1817))
            Ov002_QueueAddSlotEffect(other,i,0x1817,3,0);
    }
    return 1;
}
