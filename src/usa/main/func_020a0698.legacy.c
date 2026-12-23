extern int func_0209da94(int,...);
extern void func_020943b0(const void *,void *,int);
extern void func_02092800(void *,int);
extern void func_0209dd68(int,int);
extern int func_0209dc3c(int,unsigned short,int,int,...);
extern unsigned char data_021a96e0[];
int func_020a0698(int a,void *b,unsigned int c,int d,unsigned short e,unsigned char f) {
 int r=func_0209da94(2,7,9);
 if(r!=0) return r;
 if(b==0) return 6;
 if(c>0x70) return 6;
 func_020943b0(b,data_021a96e0,c);
 func_02092800(data_021a96e0,c);
 func_0209dd68(0x18,a);
 r=func_0209dc3c(0x18,5,(int)data_021a96e0,c,d,e,f);
 return r==0?2:r;
}
