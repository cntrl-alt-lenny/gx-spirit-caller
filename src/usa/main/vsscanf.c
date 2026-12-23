typedef struct { char *text; int cursor; } Input;
extern int __StringRead(void *,int,int);
extern int __sformatter(int (*)(void *,int,int),Input *,int,int,int);
int vsscanf(char *src,int format,int args) {
 Input in; in.text=src;
 if(src && *src) { in.cursor=0; return __sformatter(__StringRead,&in,format,args,0); }
 return -1;
}
