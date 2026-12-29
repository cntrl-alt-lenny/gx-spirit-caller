#include "../game/ov002_effect.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDragonsGunfire(Ov002Effect *self, Ov002Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov002_ResolveLifePointChanges(self, arg);
    case 2:
        return Ov002_ResolveDestroyTarget(self, arg);
    }
    return 0;
}
