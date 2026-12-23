extern unsigned char *data_021a981c;
extern void func_020a5b8c(unsigned char *,void *);
extern int func_020a2bc8(int,int,int);
int func_020a0ff4(int a,int b) {
 unsigned char value=a;
 func_020a5b8c(&value,data_021a981c);
 return func_020a2bc8(6,b,(int)data_021a981c);
}
