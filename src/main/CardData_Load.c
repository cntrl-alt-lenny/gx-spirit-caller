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

s32 File_Load(struct M2CUnknown *, int, int);                       /* extern */
void CardData_Free();                                  /* extern */
extern struct M2CUnknown data_020c697c;
extern struct M2CUnknown data_020c6990;
extern struct M2CUnknown data_020c69a4;
extern struct M2CUnknown data_020c69c0;
extern struct M2CUnknown data_020c69d4;
extern struct M2CUnknown data_020c69e8;
extern struct M2CUnknown data_020c69fc;
extern struct M2CUnknown data_020c6a10;
extern struct M2CUnknown *gCardData;

void CardData_Load(s32 arg0) {
    CardData_Free();
    gCardData->unk30 = File_Load(&data_020c697c, 4, 0);
    gCardData->unk34 = File_Load(&data_020c6990, 4, 0);
    gCardData->unk2C = File_Load(&data_020c69a4, 4, 0);
    if (arg0 < 0) {
        return;
    }
    gCardData->unk0 = arg0;
    gCardData->unk8 = File_Load(&data_020c69c0, 4, 0);
    gCardData->unk4 = File_Load(&data_020c69d4, 4, 0);
    gCardData->unkC = File_Load(&data_020c69e8, 4, 0);
    gCardData->unk10 = File_Load(&data_020c69fc, 4, 0);
    gCardData->unk14 = File_Load(&data_020c6a10, 4, 0);
}
