extern int data_021a9864,data_021a9868; extern int (*data_021a986c)(int);
extern unsigned char data_021a9940[];
extern void func_020a6008(void),func_02096134(void *),func_020a6138(void);
extern int func_02096318(int,int); extern void func_02096340(int,int);
extern void func_020a60fc(int,int); extern void func_020a607c(int,int); extern void func_020a6048(void);
extern void func_020a6520(void *); extern void func_020a5cbc(int);
void func_020a6350(void) {
 if(data_021a9864) return;
 data_021a9864=1; func_020a6008(); data_021a9868=0; func_02096134(&data_021a9868);
 while(func_02096318(13,1)==0) {}
 func_02096340(13,(int)func_020a60fc); func_020a6138(); func_02096340(13,0);
 func_02096340(13,(int)func_020a607c); data_021a986c=0;
 func_020a6520(data_021a9940); func_02096340(17,(int)func_020a6048); func_020a5cbc(0);
}
