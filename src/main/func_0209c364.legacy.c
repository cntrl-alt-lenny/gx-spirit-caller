typedef unsigned int u32;

typedef struct {
    u32 mask, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44;
    unsigned char f48;
    char pad49[3];
    u32 flags;
    char pad38[0x10];
} Spec;

typedef struct {
    int result;
    int command;
    char pad8[0x10];
    Spec spec;
} Request;

typedef struct {
    Request *head;
    char pad4[0x110];
    u32 flags;
} Core;

extern Core data_021a84c0;
extern void func_020945f4(void *dst, int value, u32 size);

void func_0209c364(int command) {
    Request *const p = data_021a84c0.head;

    func_020945f4(&p->spec, 0, sizeof(p->spec));
    p->command = command;
    p->spec.flags = 0x3f;
    if (command != 0) {
        const u32 mask = 1 << ((command >> 8) & 0xff);
        const int type = command & 0xff;

        p->spec.mask = mask;
        p->spec.f48 = 0xff;
        if (type == 1) {
            switch (mask) {
            case 0x200:
                p->spec.f20 = 0x10;
                p->spec.f24 = 1;
                p->spec.f28 = 5;
                p->spec.f48 = 0xf0;
                break;
            case 0x2000:
                p->spec.f20 = 0x20;
                p->spec.f24 = 2;
                p->spec.f28 = 5;
                p->spec.f48 = 0;
                break;
            case 0x10000:
                p->spec.f20 = 0x80;
                p->spec.f24 = 2;
                p->spec.f28 = 10;
                p->spec.f48 = 0;
                break;
            default:
                goto invalid;
            }
            p->spec.f1c = p->spec.f20;
            p->spec.flags |= 0x40;
            p->spec.flags |= 0x100;
            p->spec.flags |= 0x200;
            return;
        } else if (type == 2) {
            switch (mask) {
            case 0x40000:
            case 0x80000:
            case 0x100000:
                p->spec.f2c = 25;
                p->spec.f30 = 300;
                p->spec.f44 = 300;
                p->spec.f3c = 5000;
                p->spec.flags |= 0x80;
                p->spec.flags |= 0x400;
                break;
            case 0x200000:
                p->spec.f3c = 1000;
                p->spec.f40 = 3000;
                p->spec.f34 = 17000;
                p->spec.f38 = 40000;
                p->spec.f48 = 0;
                p->spec.flags |= 0x1000;
                break;
            case 0x800000:
                p->spec.f3c = 1000;
                p->spec.f40 = 3000;
                p->spec.f34 = 68000;
                p->spec.f38 = 160000;
                p->spec.f48 = 0;
                p->spec.flags |= 0x1000;
                break;
            default:
                goto invalid;
            }
            p->spec.f1c = 0x10000;
            p->spec.f20 = 0x100;
            p->spec.f24 = 3;
            p->spec.f28 = 5;
            p->spec.flags |= 0x40;
            p->spec.flags |= 0x100;
            p->spec.flags |= 0x200;
            p->spec.flags |= 0x800;
            return;
        } else if (type == 3) {
            switch (mask) {
            case 0x2000:
            case 0x8000:
                p->spec.f20 = mask;
                p->spec.f1c = mask;
                p->spec.f24 = 2;
                p->spec.f48 = 0;
                p->spec.flags |= 0x40;
                p->spec.flags |= 0x100;
                p->spec.flags |= 0x200;
                return;
            }
        }
    invalid:
        p->command = 0;
        p->spec.mask = 0;
        data_021a84c0.head->result = 3;
        return;
    }
}
