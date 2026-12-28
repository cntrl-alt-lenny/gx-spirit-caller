typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
    unsigned short selected : 8;
    unsigned short flags : 8;
} State;
typedef struct {
    unsigned char pad0[0x55c];
    int right, left;
    unsigned char pad1[0xd0];
    unsigned int bits;
} Context;
typedef struct { unsigned short count; unsigned char pad[50]; } Entry;
extern State gOv008_PackList;
extern Context gOv008_Shop;
extern unsigned short data_ov008_021b2b60[];
extern Entry data_ov008_021b267c[];
extern void Touch_GetPoint(int *out_a, int *out_b);
extern unsigned int Touch_IsPressed(void);
extern int Ov008_IsTouched(int a0, int a1, int a2, int a3);
extern void Ov008_LoadScrolledPacks(int count, int direction);
extern void Ov008_ScrollPackList(int x);
extern void Ov008_ChooseTouchedColumn(int x);
extern void Ov008_OrderAll(void);
extern void Ov008_OrderNone(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int a0, int r1, int r2, int r3);
extern int Ov008_HasMorePackText(void);
void Ov008_TouchPackList(void) {
    int x, y;
    int count, step, end;
    Touch_GetPoint(&x, &y);
    if (Ov008_IsTouched(2,164,44,190)) {
        if (Touch_IsPressed()) gOv008_Shop.left = 1;
        gOv008_Shop.bits |= 2;
    } else gOv008_Shop.left = 0;
    if (Ov008_IsTouched(227,164,253,190)) {
        if (Touch_IsPressed()) gOv008_Shop.right = 1;
        gOv008_Shop.bits |= 1;
    } else gOv008_Shop.right = 0;
    if (data_ov008_021b2b60[45] > 6) {
        if (Ov008_IsTouched(19,126,40,150)) {
            gOv008_Shop.bits |= 16;
            if (data_ov008_021b2b60[44] == 0) {
                if (gOv008_PackList.value != 0) {
                    gOv008_PackList.value--;
                    Ov008_LoadScrolledPacks(1,0);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (Ov008_IsTouched(2,65,10,81)) {
            if (data_ov008_021b2b60[44] == 0) {
                if (gOv008_PackList.value != 0) {
                    gOv008_PackList.value--;
                    Ov008_LoadScrolledPacks(1,0);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (Ov008_IsTouched(214,126,235,150)) {
            gOv008_Shop.bits |= 32;
            if (data_ov008_021b2b60[44] == 0) {
                if (gOv008_PackList.value < data_ov008_021b2b60[45] - 6) {
                    gOv008_PackList.value = (unsigned short)(gOv008_PackList.value + 1);
                    Ov008_LoadScrolledPacks(1,1);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (Ov008_IsTouched(246,65,254,81)) {
            if (data_ov008_021b2b60[44] == 0) {
                if (gOv008_PackList.value < data_ov008_021b2b60[45] - 6) {
                    gOv008_PackList.value = (unsigned short)(gOv008_PackList.value + 1);
                    Ov008_LoadScrolledPacks(1,1);
                    data_ov008_021b2b60[44] = 8;
                }
            } else data_ov008_021b2b60[44]--;
        }
        if (Ov008_IsTouched(40,126,214,150)) {
            gOv008_Shop.bits |= 256;
            Ov008_ScrollPackList(x);
            data_ov008_021b2b60[44] = 0;
        }
    }
    count = data_ov008_021b2b60[45];
    if ((unsigned int)count > 6) count = 6;
    step = 240 / (count * 2);
    end = step + 8;
    end += step * count * 2;
    end -= 16;
    if (Ov008_IsTouched(step - 8,36,end,100)) {
        if (Touch_IsPressed()) {
            gOv008_PackList.selected = (unsigned short)(gOv008_PackList.value + gOv008_PackList.upper);
        }
        Ov008_ChooseTouchedColumn(x);
    } else gOv008_PackList.selected = 26;
    if (Ov008_IsTouched(46,164,72,190)) {
        gOv008_Shop.bits |= 4;
        if (Touch_IsPressed()) {
            if (data_ov008_021b267c[gOv008_PackList.value + gOv008_PackList.upper].count != 0) {
                Ov008_OrderAll();
                Sound_PlayEffect(58,-1,0,1);
            } else Sound_PlayEffect(67,-1,0,1);
        }
    }
    if (Ov008_IsTouched(74,164,100,190)) {
        gOv008_Shop.bits |= 8;
        if (Touch_IsPressed()) {
            if (data_ov008_021b267c[gOv008_PackList.value + gOv008_PackList.upper].count != 0) {
                Ov008_OrderNone();
                Sound_PlayEffect(67,-1,0,1);
            }
        }
    }
    if (!Ov008_HasMorePackText()) return;
    if (!Ov008_IsTouched(227,0,256,20)) return;
    gOv008_Shop.bits |= 1024;
}
