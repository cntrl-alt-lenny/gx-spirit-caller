extern unsigned char *gMbWork;
extern unsigned char *func_020a5b8c(unsigned char *src,void *dst);
extern int func_020a2bc8(int,int,int);
int func_020a0ff4(int a,int b) {
 unsigned char value=a;
 func_020a5b8c(&value,gMbWork);
 return func_020a2bc8(6,b,(int)gMbWork);
}
