typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 unused00[0xa90];
    u8 state;
    u8 unusedA91[7];
    u32 attempts;
    u32 timer;
    u8 unusedAA0[0xc];
    u8 request;
} WirelessControl;

extern WirelessControl *data_ov004_02293c6c;
extern void func_020a39ec(void);
extern int func_ov004_021fb8f8(void);
extern void func_ov004_021fb954(void);
extern int func_ov004_021fc2ac(void);
extern int func_ov004_021fcfe0(void);
extern void func_ov004_021fd01c(void);
extern void func_ov004_021fd034(void);
extern void func_ov004_021fd220(void);
extern void func_ov004_021fd254(void);
extern void func_ov004_021fd440(void);
extern void func_ov004_021fd464(void);
extern int func_ov004_021fd9d8(void);

void func_ov004_021fd57c(void) {
    switch (data_ov004_02293c6c->state) {
    case 0:
        break;
    case 1:
        if (data_ov004_02293c6c->request == 1) {
            data_ov004_02293c6c->request = 0;
            func_ov004_021fd9d8();
        } else if (data_ov004_02293c6c->request == 2) {
            data_ov004_02293c6c->request = 0;
            data_ov004_02293c6c->state = 34;
        }
        break;
    case 2:
        func_ov004_021fd464();
        break;
    case 3:
        func_ov004_021fd440();
        data_ov004_02293c6c->state = 4;
        break;
    case 4:
        data_ov004_02293c6c->attempts++;
        func_ov004_021fd254();
        break;
    case 5:
    case 6:
        func_ov004_021fd254();
        break;
    case 7:
        func_ov004_021fd220();
        break;
    case 8:
    case 9:
    case 10:
        func_ov004_021fd034();
        break;
    case 11:
        func_ov004_021fd01c();
        break;
    case 16:
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 17;
        break;
    case 17:
        if (data_ov004_02293c6c->timer++ > 30) {
            func_ov004_021fcfe0();
        }
        break;
    case 18:
        func_020a39ec();
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 22;
        break;
    case 19:
        if (data_ov004_02293c6c->timer++ > 30) {
            if (func_ov004_021fc2ac() == 1) {
                func_ov004_021fb8f8();
                data_ov004_02293c6c->state = 20;
            }
        }
        break;
    case 21:
        func_ov004_021fb954();
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 22;
        break;
    case 22:
        if (data_ov004_02293c6c->timer++ > 30) {
            if (func_ov004_021fc2ac() == 1) {
                func_ov004_021fb8f8();
                data_ov004_02293c6c->state = 23;
            }
        }
        break;
    case 24:
        func_ov004_021fb954();
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 25;
        break;
    case 25:
        if (data_ov004_02293c6c->timer++ > 30) {
            if (func_ov004_021fc2ac() == 1) {
                func_ov004_021fb8f8();
                data_ov004_02293c6c->state = 26;
            }
        }
        break;
    case 27:
        func_ov004_021fb954();
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 28;
        break;
    case 28:
        if (data_ov004_02293c6c->timer++ > 30) {
            if (func_ov004_021fc2ac() == 1) {
                func_ov004_021fb8f8();
                data_ov004_02293c6c->state = 29;
            } else if (data_ov004_02293c6c->timer % 30 == 1 &&
                       data_ov004_02293c6c->timer > 55) {
                func_ov004_021fb954();
            }
        }
        break;
    case 32:
        func_ov004_021fb954();
        data_ov004_02293c6c->timer = 0;
        data_ov004_02293c6c->state = 33;
        break;
    case 33:
        if (data_ov004_02293c6c->timer++ > 30) {
            if (func_ov004_021fc2ac() == 1) {
                func_ov004_021fb8f8();
                data_ov004_02293c6c->state = 34;
            }
        }
        break;
    case 30:
        func_ov004_021fb954();
        break;
    case 34:
        break;
    }
}
