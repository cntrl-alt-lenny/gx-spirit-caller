typedef struct { unsigned int a,b; char pad8[0x14]; unsigned int low8:8; unsigned int:24; char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { char pad0[0x18]; unsigned int f_18; char pad1[4]; unsigned int f_20; } state_02001d98_t;
struct Mode { int pad; unsigned chan:3; };
extern struct Mode data_02104e6c;
extern char data_ov006_021ce0a8[],data_ov006_021ce0ac[];
extern void func_02001cec(state_t *,int,int);
extern void func_02001d48(int);
extern void func_02001d78(state_02001d98_t *,int);
extern void func_0200506c(int,char *,int,int,int,int);
extern int func_02005538(char *,int,int);
extern char *func_0202c06c(int id);
extern int func_0208dd04(void);
extern void func_02094410(int,int,int);
extern int OS_SPrintf(char *,const char *,...);
extern char *func_020aae1c(char *,const char *);
int func_ov006_021c71bc(char *obj) {
    char buf[64];
    int base = func_0208dd04();
    int whole, value, width;
    func_02094410(0,base+0xc20,0x800);
    func_02001cec((state_t *)(obj+4),0x20,2);
    func_02001d48(data_02104e6c.chan);
    func_02001d78((state_02001d98_t *)(obj+4),5);
    if (*(int *)(obj+0x54)) {
        value=*(int *)(obj+0x4c);
        whole=value/10;
        if (whole>=50) {
            OS_SPrintf(buf,func_0202c06c(0x1d0),*(int *)(obj+0x50),whole%1000,value%10);
            if (*(int *)(obj+0x4c)/10>=100) {
                func_020aae1c(buf,data_02104e6c.chan==0 ? data_ov006_021ce0a8 : data_ov006_021ce0ac);
            }
        } else {
            OS_SPrintf(buf,func_0202c06c(0x1cf),*(int *)(obj+0x50));
        }
    } else {
        OS_SPrintf(buf,func_0202c06c(0x1ce),(*(int *)(obj+0x4c)/10)%1000);
        if (*(int *)(obj+0x4c)/10>=100) {
            func_020aae1c(buf,data_02104e6c.chan==0 ? data_ov006_021ce0a8 : data_ov006_021ce0ac);
        }
    }
    func_0200506c((int)(obj+4),buf,base+0xc20,248-func_02005538(buf,12,5),3,12);
    func_02001d78((state_02001d98_t *)(obj+4),-1);
    return 1;
}




