typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unused000[0x648];
    u16 unk648;
    u16 unk64a;
    u8 unk64c[0xa90 - 0x64c];
    u8 state;
    u8 unkA91;
    u8 unkA92;
    u8 unkA93[9];
    u32 unkA9c;
    u8 unkAA0[4];
    u32 unkAA4;
    u8 unkAA8[0xc];
    u32 unkAB4;
    u32 unkAB8;
    u32 unkABC;
    u32 unkAC0;
    u32 unkAC4;
    u32 unkAC8;
    u8 unkACC;
} WirelessControl;

typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
    u32 unk10;
    u32 unk14;
    u8 unk18;
} Params;

extern WirelessControl *data_ov004_02293c6c;
extern void func_ov004_021fb8ac(void *p);
extern void func_ov004_021fcf58(void);
extern unsigned long long func_020930b0(void);
extern int func_020444b0(int arg);
extern u32 func_ov004_021f8298(void);

void func_ov004_021fdbd8(WirelessControl *work, Params *params) {
    data_ov004_02293c6c = work;
    func_ov004_021fb8ac((u8 *)work + 0xb00);
    data_ov004_02293c6c->unk648 = 0;
    data_ov004_02293c6c->unk64a = 0;
    data_ov004_02293c6c->state = 1;
    data_ov004_02293c6c->unkA91 = 1;
    data_ov004_02293c6c->unkA9c = 0;
    func_ov004_021fcf58();
    data_ov004_02293c6c->unkAB4 = params->unk00;
    data_ov004_02293c6c->unkAB8 = params->unk04;
    data_ov004_02293c6c->unkABC = params->unk08;
    data_ov004_02293c6c->unkAC0 = params->unk0c;
    data_ov004_02293c6c->unkAC4 = params->unk10;
    data_ov004_02293c6c->unkAC8 = params->unk14;
    data_ov004_02293c6c->unkA92 = params->unk18;
    data_ov004_02293c6c->unkACC = 2;
    func_020930b0();
    func_020444b0((int)((u8 *)data_ov004_02293c6c + 0x64c));
    func_020930b0();
    data_ov004_02293c6c->unkAA4 = func_ov004_021f8298();
}
