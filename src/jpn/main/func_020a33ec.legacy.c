extern void func_02094398(int,void *,int);
extern void func_02094410(int,void *,int);
extern void func_020943b0(const void *,void *,int);
extern int func_020a328c(const unsigned short *);
extern int func_020a3338(void *,char *,int);
typedef struct { int f0; unsigned short *f4; void *f8,*fc,*f10; int f14; unsigned char f18; } Input;
void func_020a33ec(char *p,Input *in,void *extra) {
 int a,b;
 func_02094398(0,p,0x4c0); p[0x4b2]=0;
 a=func_020a3338(in->fc,p,1)==0;
 b=func_020a3338(in->f10,p,0)==0;
 if(a|b) { p[0x4b2]=1; func_02094410(0,p,0x220); }
 *(int *)(p+0x4b8)=in->f14;
 if(extra) func_020943b0(extra,p+0x220,0x16);
 p[0x236]=in->f18;
 func_020943b0(in->f4,p+0x238,(unsigned short)(func_020a328c(in->f4)*2));
 func_020943b0(in->f8,p+0x298,0xc0);
 p[0x358]=1; *(unsigned short *)(p+0x35a)=1; *(unsigned short *)(p+0x4b0)=1;
}
