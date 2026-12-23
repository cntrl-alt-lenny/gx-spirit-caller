extern int func_0209db3c(void);
extern void func_0209dd68(int,int);
extern int func_0209dc3c(int,unsigned short,...);
int func_020a0628(int a,int b) {
 int r=func_0209db3c();
 if(r!=0) return r;
 if(b!=0 && b!=1) return 6;
 func_0209dd68(0x19,a);
 r=func_0209dc3c(0x19,1,b);
 return r==0?2:r;
}
