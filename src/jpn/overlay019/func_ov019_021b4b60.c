typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { char *v[6]; } Labels;
extern char data_02102bb0[];
typedef struct { int unused; unsigned int mode:3; unsigned int:29; char pad[0x920]; int level, stage; } System;
extern System data_02104e6c;
extern Labels data_ov019_021b593c;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001d48(int arg);
extern void func_0200506c(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int func_02005488(char *text, int size);
extern int func_020117b0(int a,int b,int c,int d,int e);
extern char *func_020119e0(int i);
extern unsigned int func_02011a48(int idx);
extern int func_02018a88(int x);
extern int func_02018ce8(int arg);
extern int func_020191dc(int x);
extern char *func_0202c06c(int id);
extern int func_0208de24(void);
extern void func_02094410(int value,int dest,int size);
void func_ov019_021b4b60(int *p) {
    int id = p[0xc0/4];
    int width, level, dest;
    int x;    /* later also the label: a variable of its own does not match */
    char *text;
    func_02094410(0,func_0208de24()+0x580,0x500);
    text=func_0202c06c(id+0x578);
    func_02001cec((state_t *)data_02102bb0,20,2);
    x=0;
    width=func_02005488(text,12);
    if (0x90-width >= 20) x+=20;
    else x+=0x8e - width;
    dest=func_0208de24();
    func_0200506c((int)data_02102bb0,text,dest+0x580,x+6,1,12);
    x=0;
    func_02094410(0,func_0208de24()+0xa80,0x500);
    id=func_020191dc(id);
    level=data_02104e6c.level;
    id=func_020117b0(id,func_02018a88(level)-1,level,data_02104e6c.stage,1);
    if (id==0) text=func_0202c06c(0);
    else text=func_020119e0(id);
    func_02001cec((state_t *)data_02102bb0,20,2);
    width=func_02005488(text,12);
    if (width>0x90) {
        text=func_0202c06c(0);
        width=func_02005488(text,12);
    }
    if (0x90-width >= 20) x+=20;
    else x+=0x8e - width;
    dest=func_0208de24();
    func_0200506c((unsigned int)data_02102bb0,text,dest+0xa80,x+6,1,12);
    {
        Labels labels=data_ov019_021b593c;
        id=func_02018ce8(func_02011a48(id));
        if (id>5) id=5;
        func_02001d48(0);
        func_02094410(0,func_0208de24()+0xf80,0x3c0);
        x=(int)labels.v[id];
        func_02001cec((state_t *)data_02102bb0,10,3);
        id=func_02005488((char *)x,12);
        dest=func_0208de24();
        /* The long long cast is only there to match; with (int) this does not. */
        func_0200506c((long long)data_02102bb0,(char *)x,dest+0xf80,(0x50-id)/2,9,12);
    }
    func_02001d48(data_02104e6c.mode);
    p[0xb8/4]=0;
    p[0xbc/4]=1;
}









