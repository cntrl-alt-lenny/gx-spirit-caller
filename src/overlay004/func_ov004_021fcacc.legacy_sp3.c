typedef struct Ov004State {
    char pad0[0x13ac];
    int (*getMode)(void *key, struct Ov004State *state);
    char pad13b0[0x10];
    unsigned char key[0x50];
} Ov004State;

typedef struct {
    unsigned short unk0;
    unsigned short error;
} Ov004Result;

extern Ov004State *data_ov004_02293c68;
extern void func_ov004_021fca84(Ov004Result *result);
extern int func_020a08f4(void (*callback)(Ov004Result *), int mode, void *key);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fcacc(void) {
    int result;
    int mode;
    Ov004State *s;

    func_ov004_021fcc30(3);
    s = data_ov004_02293c68;
    mode = s->getMode(s->key, s);
    result = func_020a08f4(func_ov004_021fca84, mode, data_ov004_02293c68->key);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(9);
    return 0;
}
