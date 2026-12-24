/* Ov008_UpdateInfoForPack: index into a 0x34-byte-stride table by
 * (hibyte+lobyte) of a status halfword, notify two subsystems with the
 * looked-up entry, then decide a flag from either a threshold gate
 * (Ov008_IsTouched + func_02006148) or a bitfield test, and forward
 * it to Ov008_UpdatePackInfo.
 */

extern void Ov008_SetInfoPercent(int x);
extern void Ov008_SetInfoPack(int p0, int p1);
extern int Ov008_HasMorePackText(void);
extern int Ov008_IsTouched(int a0, int a1, int a2, int a3);
extern unsigned int func_02006148(void);
extern void Ov008_UpdatePackInfo(int a0);

typedef struct {
    unsigned short f0;
    char _pad2[2];
    int f4;
    char _pad_rest[0x34 - 8];
} Ov008Entry;
extern Ov008Entry data_ov008_021b2670[];

typedef struct {
    char _pad4[4];
    unsigned short lo : 8;
    unsigned short hi : 8;
} Dc0Hdr;
extern Dc0Hdr gOv008_PackList;

typedef struct {
    char _pad54[0x54];
    unsigned short field54;
} Bac;
extern Bac data_02104acc;

void Ov008_UpdateInfoForPack(void) {
    int flag = 0;
    int idx = gOv008_PackList.lo + gOv008_PackList.hi;
    Ov008Entry *entry = &data_ov008_021b2670[idx];

    Ov008_SetInfoPercent(entry->f4);
    Ov008_SetInfoPack(entry->f0, 0);

    if (Ov008_HasMorePackText() != 0) {
        if (Ov008_IsTouched(0xe3, 0, 0x100, 0x14) != 0) {
            if (func_02006148() != 0) flag = 1;
        } else {
            if (data_02104acc.field54 & 0x800) flag = 1;
        }
    }
    Ov008_UpdatePackInfo(flag);
}
