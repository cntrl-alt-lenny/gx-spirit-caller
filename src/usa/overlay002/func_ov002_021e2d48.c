/* When linked, return whether the table value differs from the XOR of bits 0 and 14. */
#include "ov002_core.h"

struct Ov002Self2 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short pad : 13;
    unsigned short bit14 : 1;
    unsigned short pad2 : 1;
};
extern int data_ov002_022cd65c[];

int func_ov002_021e2d48(struct Ov002Self2 *self) {
    if (D016C->f_d0c == 0)
        return 0;
    return data_ov002_022cd65c[1] != (self->b0 ^ self->bit14);
}
