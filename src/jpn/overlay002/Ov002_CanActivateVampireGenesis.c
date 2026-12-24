/* Ov002_CanActivateVampireGenesis: 021ff2cc-query forwarding predicate — require the self
 * query, then require 021ff230(self, arg1), then report 02207f4c(self, arg1). */
#include "ov002_core.h"

extern int func_ov002_021ff230(struct Ov002Self *self, int arg1);
extern int func_ov002_02207f4c(struct Ov002Self *self, int arg1);

int Ov002_CanActivateVampireGenesis(struct Ov002Self *self, int arg1) {
    if (func_ov002_021ff2cc(self, arg1) == 0)
        return 0;
    if (func_ov002_021ff230(self, arg1) == 0)
        return 0;
    return func_ov002_02207f4c(self, arg1) != 0;
}
