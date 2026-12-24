typedef unsigned int u32;
typedef unsigned short u16;
struct E { u32 id:13; u32 low:1; u32 middle:8; u32 high:8; u32 end:2; };
struct Flags { u32 index:9; u32 player:1; u32 reason:1; u32 rest:21; };
struct G { char pad[0xcec]; int player; int other[2]; int enabled; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a0[];
extern struct G data_ov002_022d008c;
extern unsigned int func_0202b824(int id);
extern int func_0202b89c(int id);
extern int func_0202b8fc(int id);
extern int func_0202e1e0(int id);
extern int func_ov002_021b3dec(int a,int b,int c);
extern int func_ov002_021b3ef8(int a,int b,int c,int d);
extern int func_ov002_021b3ffc(int a,int b,int c,int d);
extern int func_ov002_021babc8(int a,int b,int c);
extern int func_ov002_021bb1ec(int a,int b);
extern void func_ov002_021d46ac(u16 a,u16 b,u16 c,u16 d);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d5b60(int a,int b,int c,int d);
extern void func_ov002_021df590(int a,int b);
extern void func_ov002_021df5e4(int a,int b);
extern void func_ov002_021df618(int a,int b);
extern void func_ov002_021e267c(int player,int a,int b,int c);
extern void func_ov002_021e269c(int a,int b);
/* Original leaves the unused argument of these two helpers unset. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_021e2ca4(int a,int b,int c,int d);
extern int func_ov002_021e2fc4(int a,int b,int c);
extern int func_ov002_021fbe40(int a);
extern void func_ov002_02244efc(int a,u32 b);
extern void func_ov002_022537d4(int a,int b,int c);
#define INDEX(p) ((p)->low + ((p)->high << 1))
int func_ov002_021e05f4(int player, int count, int reason) {
    int a,b,special,any,overflow;
    unsigned long offset;
    u32 other;
    int i;
    int id;
    struct E *p;
    struct Flags flags, flags2;
    a=func_ov002_021b3dec(player,11,0x123b);
    b=func_ov002_021b3dec(player,11,0x188c);
    offset=func_ov002_021b3dec(player,11,0x18d5);
    special=reason==0x1209 ? 1:0;
    any=offset | (b | (special | a));
    offset=(player&1)*0x868;
    overflow=(u32)count > *(u32 *)(data_ov002_022cf09c+offset) ? 1:0;
    if(count<=0) return 0;
    if(data_ov002_022d008c.enabled!=0) {
        other=1-player;
        if(func_ov002_021bb1ec(other,0x178b)!=0) {
            func_ov002_021df590(other,0x178b);
            return 0;
        }
    } else if(player==data_ov002_022d008c.player) {
        if(func_ov002_021b3ffc(player,11,0x1885,0)!=0) {
            func_ov002_021df5e4(1-player,0x1885);
            return 0;
        }
    }
    func_ov002_021e2a4c();
    i=0;
    if(count>0) {
    p=(struct E *)(data_ov002_022cf08c+offset+0x260);
    do {
        int packed=player?0x8000:0;
        int flag=reason?1:0;
        packed |= 0x55;
        func_ov002_021d46ac((u16)packed,(u16)flag,1,0);
        if(!overflow) {
            flags.player=player;
            flags.reason=reason!=0;
            flags.index=INDEX(p);
            func_ov002_02244efc(0x19,*(u32 *)&flags);
            if(any) {
                id=p->id;
                func_ov002_021df618(player,id);
                func_ov002_021e269c(player,INDEX(p));
                if(a && func_0202e1e0(id) && func_0202b89c(id)>=0x5dc)
                    func_ov002_021e267c(player,0x123b,2,(u16)INDEX(p));
                if(b && func_0202e1e0(id) && func_0202b8fc(id)<=0x5dc) {
                    if(!func_ov002_021b3ef8(player,11,0x12a1,INDEX(p)))
                        func_ov002_021e267c(player,0x188c,2,(u16)INDEX(p));
                }
                if(special && func_0202b824(id)==0x16)
                    func_ov002_021e267c(player,0x1209,2,(u16)INDEX(p));
            }
            switch(p->id) {
            case 0x12a1:
                if(func_ov002_021b3ef8(player,11,0x12a1,INDEX(p))) {
                    if(!func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|0x2500000|0x30000000|(u16)p->id,(u16)INDEX(p),*(u32 *)&flags))
                        func_ov002_021d5b60(player,11,0x12a1,INDEX(p));
                }
                break;
            case 0x17cc:
                if(reason) func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|0x500000|(u16)p->id,(u16)INDEX(p),0);
                break;
            }
        }
        p++; i++;
    } while(i<count);
    }
    func_ov002_021e2b6c();
    if(overflow) return 0;
    func_ov002_022537d4(player,0x1405,1);
    other=1-player;
    {
        struct E *q;
        u32 command;
        int k;
        q=(struct E *)(data_ov002_022cf08c+(other&1)*0x868+0x94);
        command=(((u32)other<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=5;k<10;k++,q=(struct E *)((char *)q+0x14)) {
            if(func_ov002_021babc8(other,k,0x1353)) {
                flags2.player=player;
                flags2.reason=1;
                flags2.index=0;
                u32 packed=command|((u32)((unsigned long long)k<<16)&0x1f0000);
                func_ov002_021e2fc4(packed|(u16)q->id,(u16)INDEX(q),*(u32 *)&flags2);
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
            r=(struct E *)(data_ov002_022cf08c+(side&1)*0x868+0x94);
            q=data_ov002_022cf08c+(side&1)*0x868+0x64;
            for(k=5;k<10;r=(struct E *)((char *)r+0x14),q+=0x14,k++) {
                if(r->id==0x1802 && *(u16 *)(q+0x38)!=0 && !((*(u32 *)(q+0x40)>>1 | *(u32 *)(q+0x40)>>2)&1))
                    func_ov002_021d58dc(side,k,0x1802,1,(u16)amount);
            }
        }
    }
    if(!reason && func_ov002_021b3dec(player,11,0x1911)) {
        struct E *r;
        u32 command;
        int k;
        r=(struct E *)(data_ov002_022cf08c+offset+0x30);
        command=(((u32)player<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=0;k<=4;k++,r=(struct E *)((char *)r+0x14)) {
            if(func_ov002_021babc8(player,k,0x1911))
                func_ov002_021e2fc4(command|((u32)((unsigned long long)k<<16)&0x1f0000)|0x1911,(u16)INDEX(r),0);
        }
    }
    if(data_ov002_022d008c.enabled==0 && data_ov002_022d008c.player==player) {
        char *q;
        struct E *r;
        u32 command;
        char *localbase;
        int k;
        localbase=data_ov002_022cf08c+offset;
        any=(((u32)player<<31)&0x80000000);
        {
            q=localbase+0x64;
            r=(struct E *)(localbase+0x94);
            command=any|0x200000;
            for(k=5;k<10;k++,q+=0x14,r=(struct E *)((char *)r+0x14)) {
                if(func_ov002_021babc8(player,k,0x16cd) && !((*(u32 *)(q+0x40)>>5)&1)) {
                    if(func_ov002_021e2fc4(command|((u32)((unsigned long long)k<<16)&0x1f0000)|0x16cd,(u16)INDEX(r),0))
                        func_ov002_021e2ca4(player,k,5,1);
                }
            }
        }
        {
            int index;
            struct E *t;
            u32 cmd;
            player=0;
            if((u32)player<*(u32 *)(data_ov002_022cf0a0+offset)) {
                t=(struct E *)(localbase+0x418);
                cmd=any|0x4e1a61;
                do {
                    index=INDEX(t);
                    if(t->id==0x1a61 && !((*(u32 *)t<<10)>>31) && !func_ov002_021fbe40(index))
                        func_ov002_021e2fc4(cmd,(u16)index,0);
                    player++; t++;
                } while((u32)player<*(u32 *)(localbase+0x14));
            }
        }
    }
    for(i=0;i<=4;i++) {
        if(func_ov002_021babc8(other,i,0x1817))
            func_ov002_021d58dc(other,i,0x1817,3,0);
    }
    return 1;
}
