typedef struct {
    short v[12];
} Big;

typedef struct {
    unsigned short v[4];
} Small;

typedef struct {
    short a, b, c;
} Tri;

typedef struct {
    char pad0[0x68];
    short v[16];
} Obj;

extern Big gDefaultLightDirections;
extern Small gScriptLightColours;
extern void VEC_Fx16Normalize(short *a, short *out);

int Script_ResetLights(Obj *o) {
    Big big = gDefaultLightDirections;
    Small small = gScriptLightColours;
    int i;
    short *dst;
    short *src;
    short *arg;

    src = big.v;
    arg = src;
    dst = o->v;
    for (i = 0; i < 4; i++) {
        VEC_Fx16Normalize(arg, src);
        *(Tri *)dst = *(Tri *)src;
        dst[3] = small.v[i];
        src += 3;
        dst += 4;
        arg += 3;
    }
    return 1;
}
