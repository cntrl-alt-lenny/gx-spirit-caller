#include "ov002_core.h"

struct Ov0286df0Self {
    char _pad0[2];
    unsigned short b0 : 1;
};

extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersWithFilters(int a, int b, int c);

int Ov002_AiRepliesWithSkillDrain(struct Ov0286df0Self *self) {
    int result;

    if (D016C->f_cf8 == 3) {
        result = Ov002_CountMonsters(1 - self->b0);
        return (result > 0) ? 1 : 0;
    }
    result = Ov002_CountMonstersWithFilters(1 - self->b0, 1, 0);
    return (result > 0) ? 1 : 0;
}
