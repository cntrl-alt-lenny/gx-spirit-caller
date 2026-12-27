#include <nitro/mi.h>

typedef struct {
    unsigned int w[26];
} Prefix;

typedef struct {
    short h0;
    unsigned char b2;
    unsigned char fl;
    char pad4[6];
    unsigned short ha;
    char padc[4];
} Slot;

typedef struct {
    Prefix prefix;
    char pad68[0x3c];
    Slot s[3];
} Obj;

typedef struct {
    char pad0[0xce];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
} Flags;
struct F02023f4c {
    char pad[0xca];
    signed short fca;
    unsigned short fcc;
};
extern int Script_UpdateCameraPlanes(Flags *object);
extern int Script_SetCameraLayerPriority(char *object);
extern int Script_SetClearColour(struct F02023f4c *self);

int Script_ResetCamera(Obj *o) {
    Prefix saved = o->prefix;
    int i;
    unsigned char *fp;

    Fill32(0, o, 0xd0);
    o->prefix = saved;
    ((Flags *)o)->b0 = 1;
    ((Flags *)o)->b1 = 1;
    Script_UpdateCameraPlanes((Flags *)o);
    Script_SetCameraLayerPriority((char *)o);
    Script_SetClearColour((struct F02023f4c *)o);
    fp = (unsigned char *)o + 0xa7;
    for (i = 0; i < 3; i++, fp += 16) {
        o->s[i].h0 = -1;
        *fp &= ~1;
    }
    return 1;
}
