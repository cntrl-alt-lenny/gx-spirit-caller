struct Obj { int f0, f4, kind, fc, f10, f14, state, value; };
extern struct { char pad[0xd4]; int value; } data_ov002_022d0e4c;
extern struct { int f0, value; } data_ov002_022d10dc;
extern int data_ov002_022d008c[];
extern int Sound_PlayEffect(int a0, int r1, int r2, int r3);

void func_ov002_0229f0d0(struct Obj *obj)
{
    if (obj->kind >= 16) {
        obj->state = 15;
        data_ov002_022d0e4c.value = data_ov002_022d0e4c.value < 2 ? 2 : data_ov002_022d0e4c.value;
        if (data_ov002_022d10dc.value == 3)
            Sound_PlayEffect(0x56, -1, 0, 3);
        else
            Sound_PlayEffect(0x38, -1, 0, 3);
    } else {
        obj->state = 1;
        data_ov002_022d0e4c.value = data_ov002_022d0e4c.value < 16 ? 16 : data_ov002_022d0e4c.value;
        switch (obj->kind) {
        case 1:
            Sound_PlayEffect(0x42, -1, 0, 1);
            break;
        case 15:
            if (obj->value == data_ov002_022d008c[0x33e])
                Sound_PlayEffect(0x42, -1, 0, 1);
            else
                Sound_PlayEffect(0x3a, -1, 0, 1);
            break;
        default:
            Sound_PlayEffect(0x3a, -1, 0, 1);
            break;
        }
    }
}

