extern struct { char pad[0x38]; int value; char gap[0xbfc]; int selected; } data_021040ac;
extern char data_ov004_0220b500[], data_ov004_022915e8[];
typedef unsigned short u16;
typedef unsigned int u32;
extern struct {
    char pad[0xa6c];
    u32 words[2];
    char gap[0x200];
    unsigned char counts[0x1000];
} data_02104f4c;
extern int func_020349ec(int a, int b);
extern void func_02012454(int index, unsigned char *src);
extern void func_020124a4(int index, unsigned char *dst);
extern int func_02034888(int p0, void *p1, int p2);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern void func_ov004_021c9ef0(int selfv);
extern void func_ov004_021cded0(int player);
extern void func_ov004_021d8cd0(void *rec);
#define F(o) (*(int *)(b+(o)))
static inline int mode(void) { return *(int *)(data_ov004_0220b500+0x44); }
int func_ov004_021cf070(void) {
    struct { u16 type; u16 payload[255]; } packet;
    u16 reply[5];
    u16 ready;
    char *b = data_ov004_0220b500;
    if (func_020349ec(3,(int)&packet)==0) return 0;
    switch(packet.type) {
    case 2:
        F(0x220)=1;
        func_ov004_021cded0(1);
        func_ov004_021d8cd0(data_ov004_022915e8);
        break;
    case 3:
        if(mode()==0) {
            F(0x230)=packet.payload[0]; F(0x228)=0;
            func_ov004_021c9ef0(0xea);
            func_02037208(0x48,-1,0,1);
        }
        break;
    case 4:
        F(0x230)=packet.payload[0]; F(0x228)=1;
        if(mode()==0) {
            func_ov004_021c9ef0(0xeb);
            func_02037208(0x3a,-1,0,1);
        }
        break;
    case 6:
        func_02012454(0,(unsigned char *)&packet.payload[0]);
        packet.type=7;
        func_020124a4(1,(unsigned char *)&packet.payload[0]);
        func_02034888(3,&packet,0x126);
        break;
    case 7:
        func_02012454(1,(unsigned char *)&packet.payload[0]);
        packet.type=8; data_021040ac.selected=(unsigned short)data_021040ac.value;
        packet.payload[0]=data_021040ac.selected;
        func_02034888(3,&packet,4);
        break;
    case 8:
        data_021040ac.selected=packet.payload[0];
        packet.type=9;
        func_02034888(3,&packet,2);
        F(0x48)=F(0x54)==10?6:5;
        break;
    case 9:
        F(0x48)=F(0x54)==10?6:5;
        break;
    case 17:
        func_02012454(0,(unsigned char *)&packet.payload[0]);
        F(0x48)=8; F(0x54)=4;
        break;
    case 18:
        F(0x54)=4; F(0x230)=0; F(0x22c)=0; F(0x228)=0; F(0x224)=0; F(0x220)=1;
        ready=2;
        func_02034888(3,&ready,2);
        break;
    case 20: {
        u32 a, c;
        reply[0]=21;
        a=data_02104f4c.words[0];
        reply[1]=a;
        reply[2]=a>>16;
        c=data_02104f4c.words[1];
        reply[3]=c;
        reply[4]=c>>16;
        func_02034888(3,reply,10);
        break;
    }
    case 22: {
        int i, index;
        u16 page = packet.payload[0];
        packet.type = 23;
        packet.payload[0] = packet.payload[1] = packet.payload[2] = packet.payload[3] = 0;
        index = page * 64;
        for (i = 0; i < 64; i++, index++) {
            if ((15 << ((i & 1) * 4)) & data_02104f4c.counts[index / 2])
                packet.payload[i >> 4] |= 1 << (i & 15);
        }
        func_02034888(3,&packet,10);
        break;
    }
    }
    return 1;
}
