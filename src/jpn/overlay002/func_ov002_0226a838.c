typedef unsigned short u16;
typedef struct { char pad[0xd8c]; int mode, active; void *side; unsigned int operation; } State;
typedef struct { char pad[0xa0]; u16 a0, a2; } Output;
typedef struct { char pad[0x300]; unsigned int padbits:9; unsigned int ready:1; unsigned int rest:22; } Flags;
typedef struct { char pad[0x808]; int busy; } Busy;
extern State data_ov002_022d008c;
extern Output data_ov002_022d0d8c;
extern Flags data_ov002_022cd888;
extern Busy data_ov002_022ce870;
extern int data_ov002_022cd65c[];
extern char data_ov002_022d0e2c[], data_ov002_022d0e3c[];
extern void func_ov002_0229cc60(int a, int b, int c);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
extern int func_ov002_0226b310(void *side, int count, int flags);
extern int func_ov002_0226b64c(void *side, int flag, int count, int mode);
extern int func_ov002_0226b808(int side, int flag, int count);
extern int func_ov002_0226bac8(int side, int id, int flag);
extern int func_ov002_0226beb8(int side, int id);
extern int func_ov002_0226ce60(int idx);
extern int func_ov002_0226c278(int a, int b, int c);
extern int func_ov002_0226c898(int a, int b, int c);
extern int func_ov002_0226a2cc(int a, int b);
extern int func_ov002_0226a398(int unused0, int arg1);
extern int func_ov002_0226cc78(int a, int b);
extern int func_ov002_0226cd9c(int idx, int unused, int p);
extern int func_ov002_0226cf1c(int a, int b);
/* Original caller passes the side although the constant-return C definition ignores it. */
extern int func_ov002_0226d440(int side);
extern int func_ov002_0226cb1c(int a, int b, int c);
extern int func_ov002_02269ab0(int a, int b, int c);
extern int func_ov002_0226a194(int a, int b, int c);
extern int Ov002_RunDamageStepRequest(int a, int b);
extern int func_ov002_0226a414(void);
extern int func_ov002_0226a640(void);
extern int func_ov002_0226d448(int player, int id, int amount);
int func_ov002_0226a838(void) {
    struct { u16 operation; char payload[16]; } message;
    int result;
    if (data_ov002_022d008c.active == 0) return 0;
    if (data_ov002_022d008c.mode != 0 && (int)data_ov002_022d008c.side == (data_ov002_022cd65c[1] ^ 1)) {
        if (data_ov002_022d008c.mode == 2) {
            message.operation = data_ov002_022d008c.operation;
            func_ov002_0229cc60((int)message.payload, (int)data_ov002_022d0e2c, 16);
            func_ov002_021b1490(30, -1, &message, 18);
            data_ov002_022d008c.mode = 1;
        }
        result = data_ov002_022cd888.ready;
    } else {
        switch (data_ov002_022d008c.operation) {
        case 1: case 2: result = func_ov002_0226b310(data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 3: result = func_ov002_0226b64c(data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2, 1); break;
        case 4: result = func_ov002_0226b64c(data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2, 0); break;
        case 5: result = func_ov002_0226b808((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 6: result = func_ov002_0226bac8((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 7: result = func_ov002_0226beb8((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 8: result = func_ov002_0226ce60((int)data_ov002_022d008c.side); break;
        case 9: result = func_ov002_0226c278((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 10: result = func_ov002_0226c898((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 11: result = func_ov002_0226a2cc((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 12: result = func_ov002_0226a398((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 13: result = func_ov002_0226cc78((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 14: result = func_ov002_0226cd9c((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 15: result = func_ov002_0226cf1c((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 16: result = func_ov002_0226d440((int)data_ov002_022d008c.side); break;
        case 17: result = func_ov002_0226cb1c((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 18: result = func_ov002_02269ab0((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 19: result = func_ov002_0226a194((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        case 20: result = Ov002_RunDamageStepRequest((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0); break;
        case 21: result = func_ov002_0226a414(); break;
        case 22: result = func_ov002_0226a640(); break;
        case 23: result = func_ov002_0226d448((int)data_ov002_022d008c.side, data_ov002_022d0d8c.a0, data_ov002_022d0d8c.a2); break;
        default: return 1;
        }
    }
    if (result != 0) {
        if (data_ov002_022ce870.busy != 0) return 1;
        if (data_ov002_022d008c.mode != 0 && (int)data_ov002_022d008c.side == data_ov002_022cd65c[1]) {
            func_ov002_021b1490(31, -1, data_ov002_022d0e3c, 16);
        }
        data_ov002_022d008c.active = 0;
    }
    return 1;
}


