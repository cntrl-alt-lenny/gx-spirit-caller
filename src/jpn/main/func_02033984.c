typedef struct {
    char         _pad[0xe98];
    unsigned int count;
} obj_020339d4_t;

extern int Dwc_GetLocalPlayerId(void);
extern int func_02046964(unsigned char id);
extern void func_020527fc(unsigned int mask, int a, int b);

void func_02033984(obj_020339d4_t *o, unsigned int mask, int a, int b) {
    unsigned int i;

    for (i = 0; i < o->count; i++) {
        if (i != Dwc_GetLocalPlayerId() && (mask & (1 << i))) {
            if (func_02046964(i) == 0) {
                mask &= ~(1 << i);
            }
        }
    }
    func_020527fc(mask, a, b);
}
