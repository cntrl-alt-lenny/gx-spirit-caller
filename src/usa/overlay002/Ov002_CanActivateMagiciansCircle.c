/* Ov002_CanActivateMagiciansCircle: gate cascade, all checks naturally predicate
 * (no plain branches in target -- every early-return is
 * cmp+movCC+ldmCCia).
 *  - FIELD_6(field_02) must == 0x12.
 *  - field_14 must be nonzero.
 *  - Ov002_GetSlotType(gOv002_Battle.f0, .f1c) must == 0x12.
 *  - Ov002_CanActivateSpecialSummonWithFreeZone(p, q) must be nonzero.
 *  - cf09c[bit0] must be nonzero.
 *  - return Ov002_CountFreeMonsterZonesFor(p, 1-bit0) != 0.
 */

#define FIELD_6(x) (((unsigned)((x) << 20)) >> 26)
#define BIT0(x)    (((unsigned)((x) << 31)) >> 31)

typedef struct {
    unsigned char  _pad_00[2];
    unsigned short field_02;
    unsigned char  _pad_04[0x10];
    unsigned int   field_14;
} obj_022094f0_t;

typedef struct {
    int f0;
    unsigned char _pad_04[0x1c - 4];
    int f1c;
} obj_022cd3f4_t;

extern obj_022cd3f4_t gOv002_Battle;
extern int data_ov002_022cf09c[];

extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(obj_022094f0_t *effect, int q);
extern int Ov002_CountFreeMonsterZonesFor(obj_022094f0_t *p, int notbit0);

int Ov002_CanActivateMagiciansCircle(obj_022094f0_t *p, void *q) {
    if (FIELD_6(p->field_02) != 0x12) {
        return 0;
    }
    if (p->field_14 == 0) {
        return 0;
    }
    if (Ov002_GetSlotType(gOv002_Battle.f0, gOv002_Battle.f1c) != 0x12) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, (int)q) == 0) {
        return 0;
    }
    if (*(int *)((char *)data_ov002_022cf09c + (BIT0(p->field_02) & 1) * 0x868) == 0) {
        return 0;
    }
    return Ov002_CountFreeMonsterZonesFor(p, 1 - BIT0(p->field_02)) != 0;
}
