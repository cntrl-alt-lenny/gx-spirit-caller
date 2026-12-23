struct M2CUnknown {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char _pad18[0x14];
    int unk2C;
    int unk30;
    int unk34;
};
#include <nitro/types.h>

s32 func_02006bf0(struct M2CUnknown *, int, int);                       /* extern */
int func_0202aeec();                                  /* extern */
extern struct M2CUnknown data_020c689c;
extern struct M2CUnknown data_020c68b0;
extern struct M2CUnknown data_020c68c4;
extern struct M2CUnknown data_020c68e0;
extern struct M2CUnknown data_020c68f4;
extern struct M2CUnknown data_020c6908;
extern struct M2CUnknown data_020c691c;
extern struct M2CUnknown data_020c6930;
extern struct M2CUnknown *data_0219a85c;

void func_0202adc8(s32 arg0) {
    func_0202aeec();
    data_0219a85c->unk30 = func_02006bf0(&data_020c689c, 4, 0);
    data_0219a85c->unk34 = func_02006bf0(&data_020c68b0, 4, 0);
    data_0219a85c->unk2C = func_02006bf0(&data_020c68c4, 4, 0);
    if (arg0 < 0) {
        return;
    }
    data_0219a85c->unk0 = arg0;
    data_0219a85c->unk8 = func_02006bf0(&data_020c68e0, 4, 0);
    data_0219a85c->unk4 = func_02006bf0(&data_020c68f4, 4, 0);
    data_0219a85c->unkC = func_02006bf0(&data_020c6908, 4, 0);
    data_0219a85c->unk10 = func_02006bf0(&data_020c691c, 4, 0);
    data_0219a85c->unk14 = func_02006bf0(&data_020c6930, 4, 0);
}
