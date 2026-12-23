extern int func_ov002_021be2a4(int,int,int);
extern void func_ov002_021d46ac(unsigned short,unsigned short,unsigned short,unsigned short);
extern void func_ov002_0225a490(void *);
extern int func_ov002_021b9dec(int,int);
extern void func_ov002_021df690(int,int);
extern void func_ov002_021df6dc(int,int);
extern void func_ov002_021ae320(int,int);
extern int func_ov002_021ae584(int);
extern void func_ov002_021dea38(int,int);
extern void func_ov002_02259204(int);
extern void func_ov002_022903f0(int,int,int (*)(int,int,int));
extern int func_ov002_0225bc0c(int,int,int);
extern int func_ov002_0225a584(void);
extern void func_ov002_0226b13c(int,int,int,int);
typedef struct { char pad[0xd2c]; int fd2c; unsigned int fd30; char rest[0x48]; } Control; extern Control data_ov002_022d008c; extern unsigned char data_ov002_022cd314[], data_ov002_022cd400[];
extern unsigned char data_ov002_022cf0cc[],data_ov002_022cf0c4[],data_ov002_022cf08c[],data_ov002_022d0d8c[];
extern int data_ov002_022cd664[];
#define S(o) (*(int *)((unsigned char *)&data_ov002_022d008c+(o)))
#define D(o) (*(int *)(data_ov002_022cd314+(o)))
int func_ov002_0225bc64(int a) {
    switch ((unsigned int)data_ov002_022d008c.fd30) {
    case 0:
        if (D(0xc) != 0) return 1;
        if (func_ov002_021be2a4(a,D(0x1c),1) == 0) {
            func_ov002_021d46ac((unsigned short)((a != 0 ? 0x8000 : 0) | 0x1b),(unsigned short)D(0x1c),1,0);
            S(0xd2c)=1;
            return 0;
        }
        func_ov002_0225a490(data_ov002_022cd400);
        D(0xc)=1;
        {
            unsigned int v, flag6, flag12, hp;
            int row,idx;
            row=(a&1)*0x868;
            idx=D(0x1c)*20;
            v=*(unsigned int *)(data_ov002_022cf0cc+row+idx);
            hp=*(unsigned short *)(data_ov002_022cf0c4+row+idx); if ((hp & ~((v>>6)&1) & ~(((v>>1)|(v>>2))&1)) != 0) {
                switch (func_ov002_021b9dec(a,D(0x1c))) {
                case 0x127d: case 0x127e: case 0x127f: case 0x12a5:
                    func_ov002_021df690(a,500); return 1;
                case 0x11cd: case 0x18a4:
                    func_ov002_021df690(a,1000); return 1;
                case 0x128f: case 0x12a0:
                    data_ov002_022d008c.fd30=100; return 0;
                case 0x1115:
                    if(data_ov002_022cd664[a]==1) S(0xd44)=0;
                    else func_ov002_021ae584(0x38);
                    data_ov002_022d008c.fd30=200; return 0;
                }
            }
        }
        return 1;
    case 100:
        func_ov002_021ae320(a,0xe0);
        if(data_ov002_022cd664[a]==1) func_ov002_022903f0(a,1,func_ov002_0225bc0c);
        else func_ov002_02259204((int)func_ov002_0225bc0c);
        data_ov002_022d008c.fd30++; return 0;
    case 101:
        if(S(0xd50)!=0 && S(0xd64)==11) {
            func_ov002_021dea38(S(0xd70),S(0xd74)+S(0xd78));
            data_ov002_022d008c.fd30++; return 0;
        }
        data_ov002_022d008c.fd30--; return 0;
    case 102:
        return func_ov002_0225a584()==0;
    case 200:
        func_ov002_0226b13c(a,D(0x1c),1,S(0xd44));
        data_ov002_022d008c.fd30++; return 0;
    case 201:
        if(*(unsigned short *)(data_ov002_022d0d8c+0xb2)==0)
            func_ov002_021df6dc(a,*(int *)(data_ov002_022cf08c+(a&1)*0x868)>>1);
        return 1;
    }
    return 1;
}



