typedef unsigned long long u64;
typedef struct Config {
    unsigned short name[26];
    char text[12];
    void *(*alloc)(int, int);
    void (*tail)(int, int, int);
} Config;
extern char *data_0219db98;
extern int data_0219db94;
extern void (*data_0219db9c)(void *,void *,int);
extern void func_02040208(int *out);
extern int func_0204029c(void);
extern void func_0204032c(void);
extern int func_020404dc(Config *config, void *arg);
extern void func_0204543c(int a,int b,int c);
extern void *func_0204547c(int a,int b);
extern int func_0204591c(unsigned short *arr);
extern void func_02047d74(int a,int b,int c,int d);
extern void func_02047e2c(void *,void *,int);
extern void func_02048040(int,int);
/* The existing void thunk declaration loses the result consumed here. */
extern int func_0205311c(void *p);
extern u64 func_02092fc8(void);
extern void func_02094500(void *,int,unsigned int);
extern void func_02094688(const void *,void *,unsigned int);
extern void func_020aad04(char *,const char *);
extern u64 _ll_udiv(u64,u64);
void func_02047978(void) {
    struct { int code; char pad[0x46]; char a[0x12d]; char b[0x4d]; } first;
    int second[113];
    Config config;
    if (func_0204029c()==0x15) {
        func_02040208(&first.code);
        func_020aad04(data_0219db98+0x48,first.a);
        func_020aad04(data_0219db98+0x148,first.b);
        func_0204032c();
        func_0204543c(0,*(int *)(data_0219db98+0x24),0);
        *(int *)(data_0219db98+0x24)=0;
        if (func_0205311c(*(void **)(data_0219db98+0x1c))) {
            data_0219db9c(data_0219db98+0x48,data_0219db98+0x148,data_0219db94);
        } else {
            func_02047d74((int)(data_0219db98+0x48),(int)(data_0219db98+0x148),(int)func_02047e2c,3);
        }
    } else {
        if (func_0204029c()==0) return;
        if (_ll_udiv((func_02092fc8()-*(u64 *)(data_0219db98+0x28))<<6,0x82ea)>0x2710) {
            func_02040208(second);
            func_0204032c();
            func_0204543c(0,*(int *)(data_0219db98+0x24),0);
            *(int *)(data_0219db98+0x24)=0;
            func_02048040(2,second[0]);
        } else {
            func_0204032c();
            func_02094500(&config,0,0x48);
            func_02094688(*(void **)(data_0219db98+0x10),&config,(func_0204591c(*(unsigned short **)(data_0219db98+0x10))<<1)+2);
            func_020aad04(config.text,data_0219db98+0x251);
            config.alloc=func_0204547c;
            config.tail=func_0204543c;
            func_020404dc(&config,*(void **)(data_0219db98+0x24));
        }
    }
}


