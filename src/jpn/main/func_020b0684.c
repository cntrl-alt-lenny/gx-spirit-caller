typedef unsigned char u8;
typedef short s16;
struct Num { u8 flag0; u8 pad1; s16 exp; u8 len; u8 digits[32]; };
extern void func_020b05e8(struct Num *p, const char *s, int exp);
extern void func_020b0464(struct Num *p, const struct Num *a, const struct Num *b);
extern const char data_02102a68[], data_02102a98[], data_02102ac0[], data_02102ad8[];
extern const char data_02102ae8[], data_02102af0[], data_02102af8[], data_02102b00[], data_02102b08[], data_02102b0c[], data_02102b10[], data_02102b14[], data_02102b18[], data_02102b1c[], data_02102b20[], data_02102b24[], data_02102b28[], data_02102b2c[], data_02102b30[], data_02102b34[], data_02102b38[];
void func_020b0684(struct Num *p, int n) {
    struct Num b, a;
    switch(n) {
    case -64: func_020b05e8(p,data_02102a68,-20); return;
    case -53: func_020b05e8(p,data_02102a98,-16); return;
    case -32: func_020b05e8(p,data_02102ac0,-10); return;
    case -16: func_020b05e8(p,data_02102ad8,-5); return;
    case -8: func_020b05e8(p,data_02102ae8,-3); return;
    case -7: func_020b05e8(p,data_02102af0,-3); return;
    case -6: func_020b05e8(p,data_02102af8,-2); return;
    case -5: func_020b05e8(p,data_02102b00,-2); return;
    case -4: func_020b05e8(p,data_02102b08,-2); return;
    case -3: func_020b05e8(p,data_02102b0c,-1); return;
    case -2: func_020b05e8(p,data_02102b10,-1); return;
    case -1: func_020b05e8(p,data_02102b14,-1); return;
    case 0: func_020b05e8(p,data_02102b18,0); return;
    case 1: func_020b05e8(p,data_02102b1c,0); return;
    case 2: func_020b05e8(p,data_02102b20,0); return;
    case 3: func_020b05e8(p,data_02102b24,0); return;
    case 4: func_020b05e8(p,data_02102b28,1); return;
    case 5: func_020b05e8(p,data_02102b2c,1); return;
    case 6: func_020b05e8(p,data_02102b30,1); return;
    case 7: func_020b05e8(p,data_02102b34,2); return;
    case 8: func_020b05e8(p,data_02102b38,2); return;
    }
    func_020b0684(&b,(n + (int)(((unsigned)n & 0x80000000) >> 31)) >> 1);
    func_020b0464(p,&b,&b);
    if (!(n&1)) return;
    a=*p;
    if(n>0) func_020b05e8(&b,data_02102b1c,0);
    else func_020b05e8(&b,data_02102b14,-1);
    func_020b0464(p,&a,&b);
}



