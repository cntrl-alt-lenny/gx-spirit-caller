typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Obj {
    u16 id;
    u16 player : 1;
    u16 index : 5;
    u16 pad : 6;
    u16 zone : 2;
    u16 flip : 1;
    u16 top : 1;
    u16 pad4;
    u16 kind : 8;
    u16 rest : 8;
} Obj;
extern int func_ov002_021b8f10(Obj *o);
extern unsigned int Card_GetType(int id);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int func_ov002_021c1ef0(Obj *card, int side, int slot);
extern int Ov002_IsAlternateEffectTarget(void *arg0, int player, int idx);
extern char data_ov002_022cf1a4[];
#define SLOT(o) (*(u16 *)(data_ov002_022cf1a4 + ((o)->player & 1) * 0x868 + (o)->index * 20))
int Ov002_CanActivateFiendsHandMirror(Obj *self, Obj *other) {
    int player, idx;
    u16 saved;
    if (!other) return 0;
    if (func_ov002_021b8f10(other) &&
        1 - self->player == (other->player ^ other->flip) &&
        Card_GetType(other->id) == 0x16 && other->zone == 0) {
        saved = SLOT(self);
        SLOT(self) = 1;
        for (player = 0; player < 2; player++) {
            for (idx = 0; idx <= 10; idx++) {
                if (idx < 5 && !Ov002_IsTrapMonster(player, idx)) continue;
                if (func_ov002_021c1ef0(self, player, idx) && Ov002_IsAlternateEffectTarget(other, player, idx)) {
                    SLOT(self) = saved;
                    return 1;
                }
            }
        }
        SLOT(self) = saved;
    }
    return 0;
}

