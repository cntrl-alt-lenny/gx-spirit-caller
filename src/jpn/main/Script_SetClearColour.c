#include <nitro/g3.h>

struct F02023f4c {
    char pad[0xca];
    signed short fca;
    unsigned short fcc;
};

int Script_SetClearColour(struct F02023f4c *self) {
    G3X_SetClearColor(self->fcc, self->fca, 0x7fff, 0x3f, 0);
    return 1;
}
