typedef struct {
    char pad[0xc];
    unsigned short h_c;
} state_chain_t;

typedef struct {
    unsigned char pad[0x30];
    unsigned short f30;
} T;

typedef struct {
    char pad[8];
    int f8;
    char pad2[12];
    int f18;
} state_8_18_t;
struct Obj;
struct Pack;
extern void *NNS_G3dGetTex(void *self);
extern void *NNS_G3dGetMdlSet(state_chain_t *p);
extern int NNS_G3dTexGetRequiredSize(const unsigned short *p);
extern int NNS_G3dTex4x4GetRequiredSize(const unsigned short *p);
extern int NNS_G3dPlttGetRequiredSize(T * p);
extern void NNS_G3dTexSetTexKey(state_8_18_t *p, int a, int b);
extern void NNS_G3dPlttSetPlttKey(void *p, int value);
extern void NNS_G3dTexLoad(struct Obj *o, int flag);
extern void NNS_G3dPlttLoad(struct Obj *o, int flag);
extern int NNS_G3dBindMdlSet(struct Pack *a, void *ctx);
extern int (*data_02102014)(int size, int kind, int arg);
extern void (*data_02102018)(int value);
extern int (*data_0210201c)(int size, int flag, int arg);
extern void (*data_02102020)(int value);

int NNS_G3dResDefaultSetup(void *p) {
    void *obj;
    int a, b, c;
    int ok1, ok2, ok3;

    switch (*(unsigned int *)p) {
    case 0x30444d42:
    case 0x30585442:
        ok1 = 1;
        ok2 = 1;
        ok3 = 1;
        obj = NNS_G3dGetTex(p);
        if (obj != 0) {
            a = NNS_G3dTexGetRequiredSize(obj);
            b = NNS_G3dTex4x4GetRequiredSize(obj);
            c = NNS_G3dPlttGetRequiredSize(obj);
            if (a != 0) {
                a = data_02102014(a, 0, 0);
                if (a == 0) {
                    ok1 = 0;
                }
            } else {
                a = 0;
            }
            if (b != 0) {
                b = data_02102014(b, 1, 0);
                if (b == 0) {
                    ok2 = 0;
                }
            } else {
                b = 0;
            }
            if (c != 0) {
                c = data_0210201c(c, *(unsigned short *)((char *)obj + 0x20) & 0x8000, 0);
                if (c == 0) {
                    ok3 = 0;
                }
            } else {
                c = 0;
            }
            if (!ok1 || !ok2 || !ok3) {
                data_02102020(c);
                data_02102018(b);
                data_02102018(a);
                return 0;
            }
            NNS_G3dTexSetTexKey(obj, a, b);
            NNS_G3dPlttSetPlttKey(obj, c);
            NNS_G3dTexLoad(obj, 1);
            NNS_G3dPlttLoad(obj, 1);
        }
        if (*(unsigned int *)p == 0x30444d42) {
            struct Pack *pack = NNS_G3dGetMdlSet(p);

            if (obj != 0) {
                NNS_G3dBindMdlSet(pack, obj);
            }
        }
        return 1;
    case 0x30414342:
    case 0x30414d42:
    case 0x30415442:
    case 0x30415642:
    case 0x30505442:
        return 1;
    default:
        return 0;
    }
}
