extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int a0, int r1, int r2, int r3);
extern void Ov008_UpdateInfoForPack(void);
extern void Ov008_LoadScrolledPacks(int count, int direction);
extern void Ov008_OrderAll(void);
extern void Ov008_OrderNone(void);
extern void Ov008_TouchPackList(void);
typedef struct { char pad[4]; unsigned short lo:8; unsigned short hi:8; unsigned short selected:8; unsigned short flags:8; } State;
typedef struct { unsigned short count; char pad[50]; } Entry;
typedef struct { char pad[0x55c]; int cancel; int confirm; } Context;
typedef struct { char pad[0xa60]; unsigned int limit; } Global;
typedef struct { char pad[0x18]; unsigned int total; } Total;
typedef struct { char pad[0x54]; unsigned short pressed; unsigned short repeat; } Input;
typedef struct { char pad[0x5a]; unsigned short count; } List;
extern State gOv008_PackList;
extern Entry data_ov008_021b267c[];
extern Context gOv008_Shop;
extern Global gSave;
extern Total gOv008_CopiesPage;
extern Input gKeys;
extern List data_ov008_021b2b60;
int Ov008_UpdatePackList(void) {
    if (Touch_IsReleased() != 0) {
        if (gOv008_PackList.lo + gOv008_PackList.hi == gOv008_PackList.selected) {
            if (data_ov008_021b267c[gOv008_PackList.selected].count != 0) {
                Sound_PlayEffect(0x3a, -1, 0, 1); return 1;
            } else { Sound_PlayEffect(0x43, -1, 0, 1); return 0; }
        } else if (gOv008_Shop.cancel != 0) {
            Sound_PlayEffect(0x42, -1, 0, 1); return 2;
        } else if (gOv008_Shop.confirm != 0) {
            if (gOv008_CopiesPage.total > gSave.limit) {
                Sound_PlayEffect(0x43, -1, 0, 1); return 4;
            } else if ((int)gOv008_CopiesPage.total > 0 && gOv008_CopiesPage.total <= gSave.limit) {
                Sound_PlayEffect(0x3a, -1, 0, 1); return 3;
            }
        }
    } else if (Touch_IsHeld() != 0) {
        Ov008_TouchPackList();
    } else if (gKeys.repeat & 0x10) {
        int max = data_ov008_021b2b60.count > 6 ? 5 : data_ov008_021b2b60.count - 1;
        if (max > gOv008_PackList.hi) {
            gOv008_PackList.hi = (unsigned short)(gOv008_PackList.hi + 1);
            Sound_PlayEffect(0x38, -1, 0, 1);
        } else if (data_ov008_021b2b60.count - 6 > gOv008_PackList.lo) {
            gOv008_PackList.lo = (unsigned short)(gOv008_PackList.lo + 1);
            Ov008_LoadScrolledPacks(1, 1);
            Sound_PlayEffect(0x38, -1, 0, 1);
        }
    } else if (gKeys.repeat & 0x20) {
        if (gOv008_PackList.hi != 0) {
            gOv008_PackList.hi = (unsigned short)(gOv008_PackList.hi + 0xffff);
            Sound_PlayEffect(0x38, -1, 0, 1);
        } else if (gOv008_PackList.lo != 0) {
            gOv008_PackList.lo = (unsigned short)(gOv008_PackList.lo + 0xffff);
            Ov008_LoadScrolledPacks(1, 0);
            Sound_PlayEffect(0x38, -1, 0, 1);
        }
    } else if (gKeys.pressed & 1) {
        gOv008_PackList.selected = (unsigned short)(gOv008_PackList.lo + gOv008_PackList.hi);
        if (data_ov008_021b267c[((State *)&gOv008_PackList)->selected].count != 0) {
            Sound_PlayEffect(0x3a, -1, 0, 1); return 1;
        } else { Sound_PlayEffect(0x43, -1, 0, 1); }
    } else if (gKeys.pressed & 2) {
        Sound_PlayEffect(0x42, -1, 0, 1); return 2;
    } else if (gKeys.pressed & 0x200) {
        if (data_ov008_021b267c[gOv008_PackList.lo + gOv008_PackList.hi].count != 0) {
            Ov008_OrderAll(); Sound_PlayEffect(0x3a, -1, 0, 1);
        } else { Sound_PlayEffect(0x43, -1, 0, 1); }
    } else if (gKeys.pressed & 0x100) {
        if (data_ov008_021b267c[gOv008_PackList.lo + gOv008_PackList.hi].count != 0) Ov008_OrderNone();
        Sound_PlayEffect(0x43, -1, 0, 1);
    } else if (gKeys.pressed & 0x400) {
        if (gOv008_CopiesPage.total > gSave.limit) {
            Sound_PlayEffect(0x43, -1, 0, 1); return 4;
        } else if ((int)gOv008_CopiesPage.total > 0 && gOv008_CopiesPage.total <= gSave.limit) {
            Sound_PlayEffect(0x3a, -1, 0, 1); return 3;
        }
    }
    Ov008_UpdateInfoForPack(); return 0;
}


