#include "../game/ov002_selection.h"

typedef struct {
    unsigned int low : 8;
    unsigned int state : 8;
    unsigned int high : 16;
} State;
extern State data_ov002_022cd238;
extern unsigned int data_ov002_022ce1a8[];
extern int func_ov002_022464ec(void);
extern int func_ov002_021e4ab8(void);
extern int func_ov002_021e3cbc(void);
extern int func_ov002_021e71b8(void);

int func_ov002_021e7328(void) {
    switch (data_ov002_022cd220.part1) {
    case 0:
        if (data_ov002_022ce1a8[0x1a2] != 0)
            return func_ov002_022464ec();
        data_ov002_022cd220.part1++;
    case 1:
        if (data_ov002_022ce1a8[0x168] != 0)
            return func_ov002_021e4ab8();
        data_ov002_022cd238.state++;
    case 2:
        if (data_ov002_022ce1a8[0x166] == 0 && data_ov002_022ce1a8[0x124] != 0)
            func_ov002_021e71b8();
        data_ov002_022cd238.state++;
    case 3:
        if (data_ov002_022ce1a8[0x166] != 0)
            return func_ov002_021e3cbc();
        data_ov002_022cd238.state++;
    case 4:
        if (data_ov002_022ce1a8[0x168] != 0)
            return func_ov002_021e4ab8();
        data_ov002_022cd238.state++;
    }
    return 0;
}
