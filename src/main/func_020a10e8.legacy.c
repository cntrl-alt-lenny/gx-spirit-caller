extern unsigned char *gMbWork;
extern unsigned char *func_020a5c80(unsigned char *src,void *dst);
extern int func_020a2cbc(int,int,int);
int func_020a10e8(int a,int b) {
 unsigned char value=a;
 func_020a5c80(&value,gMbWork);
 return func_020a2cbc(6,b,(int)gMbWork);
}
