typedef struct { char *text; int cursor; } Input;
extern int func_020aaab8(void *,int,int);
extern int func_020a9d64(int (*)(void *,int,int),Input *,int,int,int);
int func_020aab3c(char *src,int format,int args) {
 Input in; in.text=src;
 if(src && *src) { in.cursor=0; return func_020a9d64(func_020aaab8,&in,format,args,0); }
 return -1;
}
