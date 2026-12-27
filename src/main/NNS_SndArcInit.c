#include <nitro/fs.h>

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    char pad0[8];
    int ctx;
    unsigned int flags;
    char pad1[0x30 - 0x10];
    Pair rec;
} Self;

typedef struct {
    int field_0;
    int field_4, field_8, field_c, field_10;
    char _pad_14[4];
    int field_18;
    int field_1c;
} Obj_t;

typedef struct {
    char pad0[0x30];
    int state;
    char io[0x48];
    Pair pair;
    int field84, field88, field8c;
} Manager;

extern Manager *gSndArcCurrent;
extern int NNS_SndArcSetup(Manager *self, int ctx, int flag);
extern int FS_ConvertPathToFileID(Pair *out, const char *name);
extern int FS_OpenFileFast(Self *self, Pair p);

void NNS_SndArcInit(Manager *self, const char *name, int a, int b) {
    self->field8c = 0;
    self->field84 = 0;
    self->field88 = 0;
    if (FS_ConvertPathToFileID(&self->pair, name) == 0) {
        return;
    }
    FS_InitFile((Obj_t *)self->io);
    if (FS_OpenFileFast((Self *)self->io, self->pair) == 0) {
        return;
    }
    self->state = 1;
    if (NNS_SndArcSetup(self, a, b) != 0) {
        gSndArcCurrent = self;
    }
}
