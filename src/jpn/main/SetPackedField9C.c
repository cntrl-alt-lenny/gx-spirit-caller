typedef struct {
    char pad[0x9c];
    unsigned int field_9c;
} T_020821e4;

extern T_020821e4 gG3dGlobal;

void SetPackedField9C(int a0, int a1, int a2, int a3, int s0, int s1) {
    gG3dGlobal.field_9c = a0 | (a1 << 4) | (a2 << 6) | s1 | (a3 << 24) | (s0 << 16);
}
