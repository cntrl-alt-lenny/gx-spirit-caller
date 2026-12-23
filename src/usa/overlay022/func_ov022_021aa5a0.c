typedef struct {
    char gap0[0x198];
    unsigned int enabled : 1;
    unsigned int rest : 31;
} OverlayState;

extern unsigned short gOv022_UpperColours[];
extern unsigned short gOv022_LowerColours[];
extern unsigned short gOv022_ShownUpperColours[];
extern unsigned short gOv022_ShownLowerColours[];
extern OverlayState data_ov022_021ac9c0;
extern void Ov022_AdjustSaturation(unsigned short *, unsigned short *, unsigned int);

void Ov022_SetBackgroundSaturation(int value) {
    unsigned int packed = ((unsigned int)(unsigned short)value << 16) | 0x100;
    Ov022_AdjustSaturation(gOv022_UpperColours, gOv022_ShownUpperColours, packed);
    Ov022_AdjustSaturation(gOv022_LowerColours, gOv022_ShownLowerColours, packed);
    data_ov022_021ac9c0.enabled = 1;
}
