extern int func_0202ada4(int);
extern void func_0202adc8(int);
extern void func_0202c01c(int);
extern int func_0202c1f8(int);
extern void func_0202c21c(int);
extern void func_020018b4(int);
extern void func_0200195c(int, int, int);
extern void func_02001d48(int);
extern int func_0203737c(int,int,int,int);
extern int func_ov006_021b5cec(void *);
extern char data_ov006_0224f224[], data_ov006_0224f260[], data_ov006_021cf090[], data_ov006_0224f328[];
extern struct { int w0; unsigned chan:3; } data_02104e6c;
typedef struct { int a,b,c,n; unsigned flag:1; } State;
extern State data_ov006_0225db00;
extern int data_ov006_0224f210[];
static inline void init(State *s, int n) {
    int flag=0; s->a=0; s->b=0; s->c=0; s->n=n; if(n>6) flag=1; s->flag=flag;
}
int func_ov006_021b4e68(void) {
    func_0202ada4((int)data_ov006_0224f224);
    func_0202adc8(data_02104e6c.chan);
    func_0202c01c(data_02104e6c.chan);
    func_0202c1f8((int)data_ov006_0224f260);
    func_0202c21c(data_02104e6c.chan);
    func_020018b4(0xa0);
    func_0200195c(4,(int)data_ov006_021cf090,0x80000);
    func_02001d48(data_02104e6c.chan);
    func_ov006_021b5cec(data_ov006_0224f328);
    data_ov006_0225db00.a=0; data_ov006_0225db00.b=0; data_ov006_0225db00.c=0; data_ov006_0225db00.n=27; data_ov006_0225db00.flag=(data_ov006_0225db00.n>6);
    func_0203737c(0x24,1,0,-1);
    data_ov006_0224f210[3]=0;
    data_ov006_0224f210[0]=2;
    return 1;
}



