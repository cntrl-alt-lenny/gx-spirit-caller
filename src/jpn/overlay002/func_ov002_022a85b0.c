typedef unsigned short u16;
typedef struct { char bytes[0x2c]; } Effect;
typedef struct { u16 a:1,b:5,c:8,d:1,e:1; } Bits;
typedef struct { signed char active,speed,angle,view; short status,x,y; Bits flags; int key,fade; } Node;
typedef struct { char pad[0xa]; Bits bits; char pad1[8]; } Entry;
typedef struct { Entry entries[8]; char pad[4]; int count,base,cur,prev,timer,pad2; unsigned int mask[1]; } Obj;
typedef struct { Obj obj; char pad[0xc]; } Panel;
typedef struct { char pad[4]; int f4; char pad8[0x2c]; int f34; } ObjA16;
typedef struct { u16 f0; u16 flag0:1,field:5,padbits:10; int pad[6]; int slots[3]; int pad2[5]; int a,pad3,b; } AEObj;
extern int data_ov002_022cd65c[];
extern char data_ov002_022d0e4c[],data_ov002_022d10dc[],data_ov002_022d008c[];
extern struct { char pad[0x20]; int flag; } data_ov002_022d1968;
extern struct { char pad[0xec]; u16 value; } data_ov002_022d1830;
extern AEObj data_ov002_022d19bc;
extern int data_ov002_022d1a84[];
extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void),Touch_IsReleased(void),Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int,int,int,int);
extern int func_ov002_021ca618(int);
extern void func_ov002_0229a304(int);
extern void func_ov002_0229d21c(Node *);
extern void func_ov002_0229e084(Obj *);
extern void func_ov002_0229e734(char *);
extern int func_ov002_022a15ec(ObjA16 *);
extern void *func_ov002_022a61e8(char *,int,int,int);
extern int func_ov002_022a6f18(char *,int,int);
extern void func_ov002_022a73a4(char *);
extern int func_ov002_022a8318(char *);
/* This caller passes self to both helpers, which ignore it. */
extern void func_ov002_022a83f4(char *);
extern int func_ov002_022a8558(char *);
extern void func_ov002_022ae884(AEObj *,u16);
extern int func_ov002_022ae8f4(void *,int);
extern void func_ov002_022ae994(AEObj *);
extern void func_ov002_022aeb08(void *,int);
extern void func_ov002_022b51d4(int *,int);
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define H(p,o) (*(u16 *)((char *)(p)+(o)))
#define B(p,o) (*(Bits *)((char *)(p)+(o)))
void func_ov002_022a85b0(char *self) {
    int i,j;
    int x,y,x2,y2;
    u16 old,flags;
    int changed,hit;
    Node *node;
    I(self,0x57c)=0;
    if (func_ov002_021ca618(data_ov002_022cd65c[1]^1)) {
        I(self,0x584)++;
        if (I(self,0x584)==30) {
            func_ov002_022ae884(&data_ov002_022d19bc,1);
            func_ov002_022a83f4(self);
        }
    } else {
        if (I(self,0x584)!=0 && !func_ov002_021ca618(data_ov002_022cd65c[1]) && data_ov002_022d19bc.f0!=0) {
            if (I(data_ov002_022d0e4c,0xc8)) func_ov002_0229a304(0);
            func_ov002_022ae884(&data_ov002_022d19bc,0);
        }
        I(self,0x584)=0;
    }
    switch (I(data_ov002_022d0e4c,0xd4)>0) { case 0:
        if ((func_ov002_021ca618(data_ov002_022cd65c[1]) || I(self,0x584)>=15) && !func_ov002_022a15ec((ObjA16 *)data_ov002_022d10dc)) {
            if (Touch_IsHeld()) {
                if (func_ov002_022a8558(self) || I(data_ov002_022d10dc,0)) {
                    changed=I(data_ov002_022d0e4c,0xd0)!=0;
                    I(data_ov002_022d0e4c,0xd0)=0;
                    Touch_GetPoint(&x,&y);
                    old=H(self,0x590);
                    hit=func_ov002_022a6f18(self,x,y);
                    if (changed || ((Bits *)&old)->a!=B(self,0x590).a || ((Bits *)&old)->b!=B(self,0x590).b || ((Bits *)&old)->c!=B(self,0x590).c) {
                        data_ov002_022d1968.flag=1;
                        data_ov002_022d1830.value=0xffff;
                        if (Touch_IsPressed()) Sound_PlayEffect(0x38,-1,0,3);
                    }
                    if (!hit) I(self,0x57c)=1;
                    if (Touch_IsPressed() && hit) {
                        if (H(self,0x594)==H(self,0x590)) {
                            I(self,0x598)=1;
                            if (Touch_IsPressedTwice()) {
                                switch (data_ov002_022d19bc.slots[0]) {
                                case 0:
                                case 1:
                                    func_ov002_022aeb08(&data_ov002_022d19bc,0);
                                    break;
                                }
                            }
                        }
                        H(self,0x594)=H(self,0x590);
                    }
                }
            } else if (Touch_IsReleased()) {
                if (func_ov002_022a8558(self)) {
                    Touch_GetPoint(&x2,&y2);
                    if (func_ov002_022a6f18(self,x2,y2) && data_ov002_022d19bc.f0 && H(self,0x594)==H(self,0x590)) {
                        if (func_ov002_022a8318(self)) func_ov002_022ae994(&data_ov002_022d19bc);
                        else if (I(self,0x598)) func_ov002_022ae8f4(&data_ov002_022d19bc,0);
                    }
                }
                H(self,0x594)=H(self,0x590);
                I(self,0x598)=0;
            } else if (!I(data_ov002_022d0e4c,0xd0)) func_ov002_022a73a4(self);
        }
    }
    for (i=0;i<2;i++) func_ov002_0229e084(&((Panel *)(self+0x3e0))[i].obj);
    for (i=0;i<2;i++) {
        for (j=0;j<5;j++) func_ov002_0229d21c(&((Node (*)[5])(self+0x1b8))[i][j]);
        for (j=0;j<=10;j++) func_ov002_0229d21c(&((Node (*)[11])self)[i][j]);
    }
    for (i=0;i<2;i++) {
        for (j=0;j<4;j++) func_ov002_0229e734(((Effect (*)[4])(self+0x280))[i][j].bytes);
    }
    if (I(self,0x578)) {
        I(self,0x578)--;
        if (I(self,0x578)==0 && I(data_ov002_022d0e4c,0xc8)) func_ov002_0229a304(0);
    }
    I(self,0x580)++;
    if (I(self,0x5c0)) I(self,0x5c0)--;
    if (I(self,0x5e8)>0) I(self,0x5e8)--;
    if (I(self,0x5e8)<0) I(self,0x5e8)++;
    if (I(self,0x620)==3 && I(self,0x624)<0x80) I(self,0x624)+=0x10;
    if (I(self,0x620)==4 && I(self,0x624)<0x100) I(self,0x624)+=0x10;
    if (I(data_ov002_022d0e4c,0xd0)==2 && I(data_ov002_022d10dc,0x10)) {
        func_ov002_022b51d4(data_ov002_022d1a84,I(data_ov002_022d10dc,0x10));
        return;
    }
    node=func_ov002_022a61e8(self,B(self,0x590).a,B(self,0x590).b,B(self,0x590).c);
    if (node && node->active) {
        flags=*(u16 *)&node->flags;
        if (((Bits *)&flags)->d || ((data_ov002_022cd65c[1]==((Bits *)&flags)->a && ((Bits *)&flags)->b!=13) || I(data_ov002_022d008c,0xd04)==3)) {
            func_ov002_022b51d4(data_ov002_022d1a84,node->key);
            return;
        }
        func_ov002_022b51d4(data_ov002_022d1a84,0);
        return;
    }
    func_ov002_022b51d4(data_ov002_022d1a84,-1);
}
