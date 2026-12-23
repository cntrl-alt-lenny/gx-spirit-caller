typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned int a,b; unsigned char pad8[0x14]; struct { unsigned int low8:8; unsigned int:24; }; unsigned char pad20[4]; struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; }; } state_t;
typedef struct { u32 f_0,f_4; } Dims02001e94;
typedef struct { char pad[0x24]; u32 f24; } Arg_02005188;
typedef struct { char pad[0x24]; u32 f24; } Arg_020051cc;
typedef struct { int f0,mode; u32 bits,mask; int f10,kind,pad18[2],index,pad24[3],count; char pad34[0x184]; int f1b8; char pad1bc[0x14]; int f1d0; int pad1d4; int f1d8; char pad1dc[0x14]; int f1f0; char pad1f4[0x40]; int f234; } Self;
typedef struct { char pad[0x68]; int *f_68; } state_ov002_022ac028_t;
struct S022abf88 { char pad0[4]; int f4; char pad1[0x60]; int *f68; char pad2[4]; int *f70; };
extern state_t data_02102bb0;
extern char data_ov002_022cbcc8[],data_ov002_022cbcd0[],data_ov002_022cbcd8[],data_ov002_022cbce0[];
extern int func_0208dd64(void);
extern int func_0208dfb8(void);
extern void func_02094410(int value,void *dest,int size);
extern void func_02001cec(state_t *p,int a,int b);
extern void func_02001e74(Dims02001e94 *p,u16 *dst,int val,int shift);
extern void func_0200516c(Arg_02005188 *a0,int a1,int a2,int a3,int a4,int a5);
extern void func_020051b0(Arg_020051cc *a0,int a1,int a2,int a3,int a4,int a5);
extern int func_02005488(char *text,int font);
extern char *func_0202b778(int idx);
extern char *func_0202b798(int idx);
extern char *func_0202b7dc(int idx);
extern int func_020a9698(char *dst,const char *fmt,...);
extern char *func_020aad04(char *dst,const char *src);
extern int func_ov002_021afa10(void);
extern int func_ov002_021afaf4(int idx);
extern void func_ov002_0229ce90(char *dst,int arg1);
extern int func_ov002_022a0e7c(Self *self,int i);
extern int func_ov002_022abe4c(struct S022abf88 *self,int idx);
extern int func_ov002_022abeec(state_ov002_022ac028_t *p,int idx);
extern void func_ov002_022ac540(Self *self);
void func_ov002_022a0fec(Self *self,int i)
{
    char text[128];
    char temp[128];
    int tile;
    int pixels;
    int map;
    int row;
    int v;
    switch(self->mode) {
    case 12:
        tile=self->count*26+1;
        pixels=func_0208dd64()+(tile<<6);
        func_02094410(0,(void *)pixels,(18-self->count)*0x680);
        row=self->count;
        map=func_0208dfb8()+(row<<6);
        func_02094410(0,(void *)map,(18-row)<<6);
        func_020a9698(text,data_ov002_022cbcc8,i);
        func_02001cec(&data_02102bb0,26,18);
        func_020051b0((Arg_020051cc *)&data_02102bb0,(int)text,pixels,104,4,12);
        func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)(map+0x46),tile,0);
        ((u16 *)map)[0x2e]=0x2281;
        ((u16 *)map)[0x2f]=0x2282;
        ((u16 *)map)[0x4e]=0x2283;
        ((u16 *)map)[0x4f]=0x2284;
        break;
    case 5:
        tile=self->count*26+0xb9;
        pixels=func_0208dd64()+(tile<<6);
        func_02094410(0,(void *)pixels,(18-self->count)*0x680);
        row=self->count;
        map=func_0208dfb8()+((row+4)<<6);
        func_02094410(0,(void *)map,(18-row)<<6);
        func_020a9698(text,data_ov002_022cbcd0,func_0202b798(i+1));
        func_02001cec(&data_02102bb0,26,2);
        func_0200516c((Arg_02005188 *)&data_02102bb0,(int)text,pixels,104-func_02005488(text,12)/2,2,12);
        func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)(map+6),tile,0);
        break;
    case 6:
        tile=self->count*26+0x49;
        pixels=func_0208dd64()+(tile<<6);
        func_02094410(0,(void *)pixels,(18-self->count)*0x680);
        row=self->count;
        map=func_0208dfb8()+((row+2)<<6);
        func_02094410(0,(void *)map,(18-row)<<6);
        v=4-func_ov002_022a0e7c(self,i)*3;
        func_020a9698(text,data_ov002_022cbcd8,v,func_0202b7dc(i+1));
        func_02001cec(&data_02102bb0,26,2);
        func_0200516c((Arg_02005188 *)&data_02102bb0,(int)text,pixels,104-func_02005488(text,12)/2,2,12);
        func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)(map+6),tile,0);
        break;
    case 10:
        tile=self->count*26+1;
        pixels=func_0208dd64()+(tile<<6);
        func_02094410(0,(void *)pixels,(18-self->count)*0x680);
        row=self->count;
        map=func_0208dfb8()+(row<<6);
        func_02094410(0,(void *)map,(18-row)<<6);
        text[0]=0x40; text[1]=0x31;
        func_020a9698(text+2,func_0202b778((u16)self->bits),i);
        func_02001cec(&data_02102bb0,26,2);
        func_020051b0((Arg_020051cc *)&data_02102bb0,(int)text,pixels,0,2,12);
        func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)(map+0x18),tile,0);
        break;
    case 3:
        tile=self->count*26+1;
        pixels=func_0208dd64()+(tile<<6);
        func_02094410(0,(void *)pixels,(18-self->count)*0x680);
        row=self->count;
        map=func_0208dfb8()+(row<<6);
        func_02094410(0,(void *)map,(18-row)<<6);
        v=func_ov002_021afaf4(i);
        if(v==0) return;
        if(func_ov002_022a0e7c(self,i)==0) {
            func_ov002_0229ce90(temp,(int)func_0202b778(v));
            func_020a9698(text,data_ov002_022cbce0,temp);
        } else {
            func_020aad04(text,func_0202b778(v));
        }
        func_02001cec(&data_02102bb0,24,18);
        func_0200516c((Arg_02005188 *)&data_02102bb0,(int)text,pixels,0,5,12);
        func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)(map+0x88),tile,0);
        break;
    default:
        if(self->mode<0) {
            self->f10=func_ov002_022abe4c((struct S022abf88 *)self,i);
            if(self->f10==0) self->f10=1;
            self->index=i;
            if(i<self->pad24[1]) {
                self->pad24[1]=i; self->f234=i;
                func_ov002_022ac540(self);
            } else if(i>=self->pad24[1]+6) {
                self->pad24[1]=i-5; self->f234=i-5;
                func_ov002_022ac540(self);
            }
            if(func_ov002_021afa10()>1 || -self->mode==0x48) {
                if(func_ov002_022abeec((state_ov002_022ac028_t *)self,self->index)>0) {
                    self->f1b8=0; self->f1d0=0; self->f1d8=1; self->f1f0=0;
                } else {
                    self->f1b8=1; self->f1d0=0; self->f1d8=0; self->f1f0=0;
                }
            }
        }
        break;
    case 9: break;
    }
}
