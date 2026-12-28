typedef unsigned short u16;
struct Ov002287Self {
    u16 id;
    u16 side : 1;
    u16 index : 5;
    u16 mode : 6;
    u16 rest : 4;
    u16 pad : 6;
    u16 value : 9;
    u16 end : 1;
};
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
struct Ov002Effect;
extern int Ov002_ResolveReviveSelf(struct Ov002287Self *effect, struct Ov002Effect *unused1);
int Ov002_ResolveMarkPlayerOrReviveSelf(struct Ov002287Self *self, struct Ov002Effect *unused1) {
    if (self->mode != 2) {
        Ov002_AddPlayerEffect(self->side, self->id, 0x11, self->value);
        return 0;
    }
    return Ov002_ResolveReviveSelf(self, unused1);
}
