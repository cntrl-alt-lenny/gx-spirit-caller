typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Input { u16 id; u16 side:1; u16 rest:15; u16 pad; u16 count:8; u16 rest2:8; };
struct Card { u32 id:13; u32 side:1; u32 pad:8; u32 value:8; u32 rest:2; };
struct Slot { struct Card bits; u32 other; u16 active; char tail[10]; };
struct Player { char pad[0xc]; u32 count; char pad2[0x20]; struct Slot slots[5]; char tail[0x7d4]; };
struct State { char pad[0x494]; u32 index; u16 list[128]; char tail[0x10]; int state; };
extern struct State data_ov002_022ce288;
extern struct Player data_ov002_022cf16c[];
struct Counts { u32 count; char pad[0x864]; };
extern struct Counts data_ov002_022cf178[];
extern u16 data_ov002_022ce720[];
extern int data_ov002_022cd744[];
extern char data_ov002_022d016c[];
extern int func_0202e79c(int);
extern void func_ov002_021ae400(int,int);
extern int func_ov002_021b9ecc(int,int);
extern int func_ov002_021de9c0(int,int);
extern int func_ov002_021e27c0(int,int);
extern int func_ov002_021ff3bc(S021ff3bc *,int);
extern int func_ov002_022107b4(int,int,int);
extern u16 func_ov002_0223de94(struct node *,int);
extern int func_ov002_022536e8(int,int,int);
extern void func_ov002_022592ec(int);
extern int func_ov002_022593f4(void);
extern void func_ov002_0226b094(int,int);
extern int func_ov002_0227adb8(int,void *,int,int);
extern void func_ov002_02290500(int,int,int);
int func_ov002_022215e8(struct Input *self, struct node *node) {
    int i, mask, side, slot, v;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        mask=0;
        for(i=0;i<((struct Input *)node)->count;i++) {
            v=func_ov002_0223de94(node,i);
            slot=(u8)((u16)v>>8);
            if((u32)slot<=4) {
                side=(u8)v;
                if(data_ov002_022cf16c[side&1].slots[slot].active!=0) {
                    if(func_0202e79c(func_ov002_021b9ecc(side,slot))!=0)
                        mask|=1<<(slot+(side<<4));
                }
            }
        }
        mask=func_ov002_021de9c0((int)self,mask);
        if(mask==0) return 0;
        data_ov002_022ce720[(data_ov002_022ce288.index&127)]=0;
        for(side=0;side<2;side++) {
            int slot;
            for(slot=0;slot<=4;slot++) {
                if(mask & (1<<(slot+(side<<4)))) {
                    struct Card *s=&data_ov002_022cf16c[side&1].slots[slot].bits;
                    data_ov002_022ce288.list[(data_ov002_022ce288.index&127)]++;
                    data_ov002_022ce288.list[(data_ov002_022ce288.index+data_ov002_022ce288.list[(data_ov002_022ce288.index&127)])&127]=s->side + (s->value << 1);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        if(func_ov002_021ff3bc((S021ff3bc *)self,(int)node)==0) return 0;
        side=self->side;
        i=0;
        if((u32)i<data_ov002_022cf178[side&1].count) do {
            if(func_ov002_022536e8(side,self->id,i)!=0) {
                func_ov002_021ae400(self->side,0x11e);
                return 0x7e;
            }
            side=self->side;
            i++;
        } while((u32)i<data_ov002_022cf16c[side&1].count);
        func_ov002_021ae400(side,0x122);
        return 0x78;
    case 0x7e:
        side=self->side;
        if(data_ov002_022cd744[side]==1) func_ov002_02290500(side,self->id,(int)func_ov002_022107b4);
        else func_ov002_022592ec((int)func_ov002_022107b4);
        return 0x7d;
    case 0x7d:
        if(func_ov002_022593f4()==0) return 0x7f;
        side=self->side;
        func_ov002_0227adb8(side,((char *)&data_ov002_022cf16c[side&1]+0x120+(*(int *)(data_ov002_022d016c+0xd78)*4)),1,self->id<<16);
        return 0;
    case 0x78:
        func_ov002_021e27c0(self->side,1);
        func_ov002_0226b094(1-self->side,self->id);
        return 0x77;
    case 0x77:
        func_ov002_021e27c0(self->side,0);
        return 0;
    default:return 0;
    }
}
