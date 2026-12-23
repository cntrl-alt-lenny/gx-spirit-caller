/* func_ov002_0226b114: masked-halfword tail-call. */

typedef struct {
    char         _pad0[0xcec];
    int          f_cec;
} state_ov002_0226b204_t;

extern state_ov002_0226b204_t data_ov002_022d008c;
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226b114(unsigned int arg) {
    func_ov002_0226ac08(data_ov002_022d008c.f_cec, 0x14, arg & 0xffffu, 0);
}
