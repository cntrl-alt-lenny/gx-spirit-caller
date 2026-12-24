typedef struct {
    char _pad00[4];
    int f4;
    char _pad08[0x2c];
    int f34;
} ObjA16;
typedef struct {
    char _pad00[0xd4];
    int fd4;
} StateA;
typedef struct {
    char _pad00[0x52];
    unsigned short f52;
} InputState;
extern StateA data_ov002_022d0e4c;
extern InputState gKeys;
extern int func_ov002_022a1760(int *p);
extern int func_ov002_022a1780(ObjA16 *s, int mode);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);

static inline int state_active(void) { return (data_ov002_022d0e4c.fd4 > 0); }

int func_ov002_022a15ec(ObjA16 *s)
{
    if (!func_ov002_022a1760((int *)s)) return 0;
    switch (state_active()) { case 0:
        if (Touch_IsHeld() || Touch_IsReleased()) {
            if (!func_ov002_022a1780(s, 0)) return 0;
        }
        if (gKeys.f52 & 0x300) return 0;
    }
    return 1;
}










