typedef unsigned int u32;

typedef struct {
    u32 pad0[5];
    u32 a : 14;
    u32 b : 1;
    u32 c : 2;
    u32 d : 1;
    u32 e : 14;
} Obj;

extern int Ov002_CanActivateEnemyOwnedMonsterToGrave(Obj *effect);

int Ov002_CanActivateFaceUpAttackEnemyToGrave(Obj *p) {
    if (Ov002_CanActivateEnemyOwnedMonsterToGrave(p)) {
        if (p->d == 0) {
            return 0;
        }
        return p->b == 0;
    }
    return 0;
}
