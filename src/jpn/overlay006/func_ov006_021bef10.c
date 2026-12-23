typedef struct { char pad[0x18]; unsigned int f18; char pad2[4]; unsigned int f20; } state_02001d98_t;
extern void func_02001d48(int arg);
extern void func_02001d64(void *p,int b,int c);
extern void func_02001d78(state_02001d98_t *p,int v);
extern void func_02004f3c(int a,char *b,int c,int d,int e,int f);
extern int func_020054d4(int a0,int a1,int a2);
extern int func_02005538(char *a0,int a1,int a2);
extern void *func_0208dcb4(void);
extern void func_02094410(int a,void *b,int c);
extern char *func_0202c06c(int id);
/* This caller supplies a third argument although the C callee ignores it. */
extern int func_ov006_021b9cec(int unused,int x,int value);
extern int func_ov006_021b9d08(int unused,int x,int value);
extern int OS_SPrintf(char *dst,const char *fmt,...);
extern char data_ov006_0224f328[];
extern unsigned short data_ov006_02257428[];
extern struct { int pad; unsigned int mode:3; } data_02104e6c;
int func_ov006_021bef10(char *obj) {
    char text[64];
    char number[32];
    char *buf;
    char *str = data_ov006_0224f328;
    buf = func_0208dcb4();
    int diff = data_ov006_02257428[0x36] - data_ov006_02257428[0x3b];
    int width,x,y;
    func_02094410(0,buf+0x40,0x1000);
    func_02001d48(data_02104e6c.mode);
    if (data_02104e6c.mode == 0) func_02001d64(obj+4,9,0);
    else func_02001d78((state_02001d98_t *)(obj+4),5);
    if (data_02104e6c.mode != 0) str = func_0202c06c(0x479);
    else if (diff == 0) str = func_0202c06c(0x476);
    else if (diff < 0) {
        if (data_02104e6c.mode == 0) func_ov006_021b9d08((int)str,(int)number,diff < 0 ? -diff : diff);
        else func_ov006_021b9cec((int)str,(int)number,diff < 0 ? -diff : diff);
        OS_SPrintf(text,func_0202c06c(0x477),number);
        str = text;
    } else {
        if (data_02104e6c.mode == 0) func_ov006_021b9d08((int)str,(int)number,diff);
        else func_ov006_021b9cec((int)str,(int)number,diff);
        OS_SPrintf(text,func_0202c06c(0x478),number);
        str = text;
    }
    if (data_02104e6c.mode == 0) width = func_020054d4((int)str,10,9);
    else width = func_02005538(str,10,5);
    if (*(int *)(obj+0x74)) { x=165-width/2; y=7; }
    else { x=165-width/2; y=13; }
    func_02004f3c((int)(obj+4),str,(int)(buf+0x40),x,y,10);
    if (*(int *)(obj+0x74) != 0) {
        str=func_0202c06c(0x47a);
        if (data_02104e6c.mode == 0) width=func_020054d4((int)str,10,9);
        else width=func_02005538(str,10,5);
        x=171-width;
        if (data_02104e6c.mode != 0) x+=16;
        func_02004f3c((int)(obj+4),str,(int)(buf+0x40),x,22,10);
    }
    func_02001d64(obj+4,0,0);
    func_02001d78((state_02001d98_t *)(obj+4),-1);
    return 1;
}




