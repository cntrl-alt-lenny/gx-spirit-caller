typedef unsigned short u16;
typedef struct { char bytes[0x2c]; } Effect;
typedef struct { u16 a:1,b:5,c:8,d:1,e:1; } Bits;
typedef struct { signed char active,speed,angle,view; short status,x,y; Bits flags; int key,fade; } Node;
typedef struct { char pad[0xa]; Bits bits; char pad1[8]; } Entry;
typedef struct { Entry entries[8]; char pad[4]; int count,base,cur,prev,timer,pad2; unsigned int mask[1]; } Obj;
typedef struct { Obj obj; char pad[0xc]; } Panel;
typedef struct { char pad[4]; int f4; char pad8[0x2c]; int f34; } ObjA16;
typedef struct { u16 f0; u16 flag0:1,field:5,padbits:10; int pad[6]; int slots[3]; int pad2[5]; int a,pad3,b; } AEObj;
extern int data_ov002_022cd73c[];
extern char data_ov002_022d0f2c[],data_ov002_022d11bc[],data_ov002_022d016c[];
extern struct { char pad[0x20]; int flag; } data_ov002_022d1a48;
extern struct { char pad[0xec]; u16 value; } data_ov002_022d1910;
extern AEObj data_ov002_022d1a9c;
extern int data_ov002_022d1b64[];
extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void),Touch_IsReleased(void),Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int,int,int,int);
extern int func_ov002_021ca6f8(int);
extern void func_ov002_0229a414(int);
extern void func_ov002_0229d32c(Node *);
extern void func_ov002_0229e194(Obj *);
extern void func_ov002_0229e844(char *);
extern int func_ov002_022a16fc(ObjA16 *);
extern void *func_ov002_022a6324(char *,int,int,int);
extern int func_ov002_022a7054(char *,int,int);
extern void func_ov002_022a74e0(char *);
extern int func_ov002_022a8454(char *);
/* This caller passes self to both helpers, which ignore it. */
extern void func_ov002_022a8530(char *);
extern int func_ov002_022a8694(char *);
extern void func_ov002_022ae9c0(AEObj *,u16);
extern int func_ov002_022aea30(void *,int);
extern void func_ov002_022aead0(AEObj *);
extern void func_ov002_022aec44(void *,int);
extern void func_ov002_022b52e4(int *,int);
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define H(p,o) (*(u16 *)((char *)(p)+(o)))
#define B(p,o) (*(Bits *)((char *)(p)+(o)))
void func_ov002_022a86ec(char *self) {
    int i,j;
    int x,y,x2,y2;
    u16 old,flags;
    int changed,hit;
    Node *node;
    I(self,0x57c)=0;
    if (func_ov002_021ca6f8(data_ov002_022cd73c[1]^1)) {
        I(self,0x584)++;
        if (I(self,0x584)==30) {
            func_ov002_022ae9c0(&data_ov002_022d1a9c,1);
            func_ov002_022a8530(self);
        }
    } else {
        if (I(self,0x584)!=0 && !func_ov002_021ca6f8(data_ov002_022cd73c[1]) && data_ov002_022d1a9c.f0!=0) {
            if (I(data_ov002_022d0f2c,0xc8)) func_ov002_0229a414(0);
            func_ov002_022ae9c0(&data_ov002_022d1a9c,0);
        }
        I(self,0x584)=0;
    }
    switch (I(data_ov002_022d0f2c,0xd4)>0) { case 0:
        if ((func_ov002_021ca6f8(data_ov002_022cd73c[1]) || I(self,0x584)>=15) && !func_ov002_022a16fc((ObjA16 *)data_ov002_022d11bc)) {
            if (Touch_IsHeld()) {
                if (func_ov002_022a8694(self) || I(data_ov002_022d11bc,0)) {
                    changed=I(data_ov002_022d0f2c,0xd0)!=0;
                    I(data_ov002_022d0f2c,0xd0)=0;
                    Touch_GetPoint(&x,&y);
                    old=H(self,0x590);
                    hit=func_ov002_022a7054(self,x,y);
                    if (changed || ((Bits *)&old)->a!=B(self,0x590).a || ((Bits *)&old)->b!=B(self,0x590).b || ((Bits *)&old)->c!=B(self,0x590).c) {
                        data_ov002_022d1a48.flag=1;
                        data_ov002_022d1910.value=0xffff;
                        if (Touch_IsPressed()) Sound_PlayEffect(0x38,-1,0,3);
                    }
                    if (!hit) I(self,0x57c)=1;
                    if (Touch_IsPressed() && hit) {
                        if (H(self,0x594)==H(self,0x590)) {
                            I(self,0x598)=1;
                            if (Touch_IsPressedTwice()) {
                                switch (data_ov002_022d1a9c.slots[0]) {
                                case 0:
                                case 1:
                                    func_ov002_022aec44(&data_ov002_022d1a9c,0);
                                    break;
                                }
                            }
                        }
                        H(self,0x594)=H(self,0x590);
                    }
                }
            } else if (Touch_IsReleased()) {
                if (func_ov002_022a8694(self)) {
                    Touch_GetPoint(&x2,&y2);
                    if (func_ov002_022a7054(self,x2,y2) && data_ov002_022d1a9c.f0 && H(self,0x594)==H(self,0x590)) {
                        if (func_ov002_022a8454(self)) func_ov002_022aead0(&data_ov002_022d1a9c);
                        else if (I(self,0x598)) func_ov002_022aea30(&data_ov002_022d1a9c,0);
                    }
                }
                H(self,0x594)=H(self,0x590);
                I(self,0x598)=0;
            } else if (!I(data_ov002_022d0f2c,0xd0)) func_ov002_022a74e0(self);
        }
    }
    for (i=0;i<2;i++) func_ov002_0229e194(&((Panel *)(self+0x3e0))[i].obj);
    for (i=0;i<2;i++) {
        for (j=0;j<5;j++) func_ov002_0229d32c(&((Node (*)[5])(self+0x1b8))[i][j]);
        for (j=0;j<=10;j++) func_ov002_0229d32c(&((Node (*)[11])self)[i][j]);
    }
    for (i=0;i<2;i++) {
        for (j=0;j<4;j++) func_ov002_0229e844(((Effect (*)[4])(self+0x280))[i][j].bytes);
    }
    if (I(self,0x578)) {
        I(self,0x578)--;
        if (I(self,0x578)==0 && I(data_ov002_022d0f2c,0xc8)) func_ov002_0229a414(0);
    }
    I(self,0x580)++;
    if (I(self,0x5c0)) I(self,0x5c0)--;
    if (I(self,0x5e8)>0) I(self,0x5e8)--;
    if (I(self,0x5e8)<0) I(self,0x5e8)++;
    if (I(self,0x620)==3 && I(self,0x624)<0x80) I(self,0x624)+=0x10;
    if (I(self,0x620)==4 && I(self,0x624)<0x100) I(self,0x624)+=0x10;
    if (I(data_ov002_022d0f2c,0xd0)==2 && I(data_ov002_022d11bc,0x10)) {
        func_ov002_022b52e4(data_ov002_022d1b64,I(data_ov002_022d11bc,0x10));
        return;
    }
    node=func_ov002_022a6324(self,B(self,0x590).a,B(self,0x590).b,B(self,0x590).c);
    if (node && node->active) {
        flags=*(u16 *)&node->flags;
        if (((Bits *)&flags)->d || ((data_ov002_022cd73c[1]==((Bits *)&flags)->a && ((Bits *)&flags)->b!=13) || I(data_ov002_022d016c,0xd04)==3)) {
            func_ov002_022b52e4(data_ov002_022d1b64,node->key);
            return;
        }
        func_ov002_022b52e4(data_ov002_022d1b64,0);
        return;
    }
    func_ov002_022b52e4(data_ov002_022d1b64,-1);
}
