typedef struct {
    char gap0[0x198];
    unsigned int enabled : 1;
    unsigned int rest : 31;
} OverlayState;

extern unsigned short data_ov022_021ac28c[];
extern unsigned short data_ov022_021ac48c[];
extern unsigned short data_ov022_021ac68c[];
extern unsigned short data_ov022_021ac88c[];
extern OverlayState data_ov022_021ac9c0;
extern void func_ov022_021ab680(unsigned short *, unsigned short *, unsigned int);

void func_ov022_021aa5a0(int value) {
    unsigned int packed = ((unsigned int)(unsigned short)value << 16) | 0x100;
    func_ov022_021ab680(data_ov022_021ac28c, data_ov022_021ac68c, packed);
    func_ov022_021ab680(data_ov022_021ac48c, data_ov022_021ac88c, packed);
    data_ov022_021ac9c0.enabled = 1;
}
