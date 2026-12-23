typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { u32 a,b,c; } Tri;
typedef struct Config {
    unsigned short name[26];
    char text[12];
    void *(*alloc)(void *, unsigned int);
    void (*free)(int,int,int);
} Config;
extern char *data_0219db98;
extern int data_0219db94;
extern void *data_0219db9c;
extern int func_0205311c(void *p);
extern int func_0205312c(void *p);
extern int func_0205314c(void *p);
extern void func_020531bc(void *self);
extern void func_02053308(void *, unsigned int, char *);
extern void func_02053654(void *, int);
extern u64 func_02092fc8(void);
extern int func_0204591c(unsigned short *arr);
extern void func_02094500(void *, int, unsigned int);
extern void func_02094688(const void *, void *, unsigned int);
extern void func_020aad04(char *, const char *);
extern void *func_0204547c(void *, unsigned int);
extern void func_0204543c(int,int,int);
extern void *func_0204545c(int,int,int);
extern int func_020404dc(Config *config, void *arg);
void func_02047b94(void *cb, int arg) {
    Config config;
    void *handle;
    u64 result;
    func_02094500(&config,0,0x48);
    data_0219db9c=cb;
    data_0219db94=arg;
    if (func_0205311c(*(void **)(data_0219db98+0x1c))) {
        func_02053308(*(char **)(data_0219db98+0x1c)+0x10,*(u32 *)(*(char **)(data_0219db98+0x1c)+0x24),data_0219db98+0x248);
    } else {
        if (!func_0205312c(data_0219db98+0x3c)) {
            if (func_0205314c(*(char **)(data_0219db98+0x1c)+4))
                *(Tri *)(data_0219db98+0x3c)=*(Tri *)(*(char **)(data_0219db98+0x1c)+4);
            else func_020531bc(data_0219db98+0x3c);
        } else {
            func_02053654(data_0219db98+0x3c,(int)((func_02092fc8()*0x5d588b656c078965ULL+0x269ec3ULL)>>32));
        }
        func_02053308(data_0219db98+0x3c,*(u32 *)(data_0219db98+0xc),data_0219db98+0x248);
    }
    func_02094688(*(void **)(data_0219db98+0x10),&config,(func_0204591c(*(unsigned short **)(data_0219db98+0x10))<<1)+2);
    func_020aad04(config.text,data_0219db98+0x251);
    config.alloc=func_0204547c;
    config.free=func_0204543c;
    handle=func_0204545c(0,0x1c10,4);
    *(void **)(data_0219db98+0x24)=handle;
    *(u64 *)(data_0219db98+0x28)=func_02092fc8();
    func_020404dc(&config,handle);
}


