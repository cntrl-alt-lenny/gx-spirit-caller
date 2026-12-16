#include <nitro/types.h>

struct Settings {
    unsigned int pad;
    unsigned mode:3;
};

typedef struct {
    const s8 *normal[4];
    const s8 *special[4];
} Formats;

extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern struct Settings data_02104f4c;
extern const Formats data_ov000_021b5744;
extern const s8 data_ov000_021b68c8[];
extern const s8 data_ov000_021b68cc[];

void func_ov000_021b0e74(int id, s8 **buffers) {
    Formats formats = data_ov000_021b5744;
    int i;

    if (id < 0) {
        id = 0;
    } else if (id > 0x5f) {
        id = 0;
    }

    if (id == 0x37) {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(buffers[i], formats.special[i], id,
                       data_02104f4c.mode ? data_ov000_021b68c8 : data_ov000_021b68cc);
        }
    } else {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(buffers[i], formats.normal[i], id);
        }
    }
}
