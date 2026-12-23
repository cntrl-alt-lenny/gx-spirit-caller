#include <nitro/types.h>
#include <nitro/os_format.h>

struct Settings {
    unsigned int pad;
    unsigned mode:3;
};

typedef struct {
    const s8 *normal[4];
    const s8 *special[4];
} Formats;

extern struct Settings data_02104e6c;
extern const Formats data_ov000_021b5650;
extern const s8 data_ov000_021b67e8[];
extern const s8 data_ov000_021b67ec[];

void func_ov000_021b0d88(int id, s8 **buffers) {
    Formats formats = data_ov000_021b5650;
    int i;

    if (id < 0) {
        id = 0;
    } else if (id > 0x5f) {
        id = 0;
    }

    if (id == 0x37) {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(buffers[i], formats.special[i], id,
                       data_02104e6c.mode ? data_ov000_021b67e8 : data_ov000_021b67ec);
        }
    } else {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(buffers[i], formats.normal[i], id);
        }
    }
}
