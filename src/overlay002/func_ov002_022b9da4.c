/* func_ov002_022b9da4: state 2 of func_ov002_022b595c, the battle between two
 * cards. One call per frame; .step picks the stage. Stage 0 chooses effect
 * and sound for both sides and shows the cards, stage 2 lists the cards that
 * func_ov002_021c7f48 reports for each side, stage 3 plays the effects and
 * hands the damage to the life display, stage 6 clears up. Returns 1 while
 * running and 0 when it is over. Field names are descriptive guesses. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

typedef struct { int key, val, pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { int x, y, z; } Vec;
typedef union {
    u16 raw;
    struct { u16 player:1, type:5, sub:8, rest:2; } b;
} Zone;
typedef struct { signed char active; char pad1[9]; u16 low:15, rotated:1; int id; } Card;
typedef struct {
    short id;
    short frame, palette;
    short x, y, z;              /* offset of an upright card */
    short rotX, rotY, rotZ;     /* offset of a rotated card */
    short scale, pad14;
    u8 kind, sub;
} CardView;
typedef struct { short kind, effect, sounds[3]; char pada[14]; } Attack;
typedef struct { unsigned id:13, rest:19; u16 f4; char pad6[14]; } Slot;
typedef struct { char pad[0x30]; Slot slots[11]; char tail[1884]; } Player;
typedef struct {
    char pad0[8];
    Obj *cutIn, *supports;
    char pad10[0x8c4];
    char names[2][40];
    char pad924[0x310];
    int shownId;
    char padc38[0x1c];
    int busy;
    unsigned int damage;        /* low half: side 0, high half: side 1 */
    int padc5c, step, timer;
    Zone zone;
    char padc6a[0x16];
    Vec pos;
    char padc8c[0x3c];
    int delay, hide;
    char padcd0[0x6c];
    int active, answered, waiting;
    int hit[2];
    int tasks[2], padd58;
    int effect[2], strength[2], sound[2];
} State;
typedef struct { int rotated, pad4[8], hit, pad28[4]; } Side;
typedef struct { int players[2], direct, padc[4], types[2], pad24[4]; Side sides[2]; } Battle;
typedef struct { int value; char pad4[52]; } SideField;     /* one field of each side, under its own symbol */
typedef struct { int pad0, visible, pad8[22], showLoss; } LifeDisplay;
typedef struct { int obj, idx; } Effect;

extern struct { int mode, player; } data_ov002_022cd73c;
extern Battle data_ov002_022cd3f4;
extern SideField data_ov002_022cd428[], data_ov002_022cd43c[], data_ov002_022cd440[], data_ov002_022cd44c[];
extern Attack data_ov002_022cce28[];
extern char data_ov002_022d1410[], data_ov002_022ccfd8[];
extern LifeDisplay data_ov002_022d1af8;
extern Effect data_ov002_022d28fc[];
extern Player data_ov002_022cf16c[];
extern unsigned int data_020cd460[], data_020cd040[];

extern void *func_020211c8(unsigned int *layout);
extern int func_0202147c(int *obj);
extern int func_020212cc(void *obj);
extern void *func_02021660(Obj *obj, int key, int idx);
extern void func_020216b0(void *part, int field, int value);
extern int func_02022234(unsigned int idx, unsigned int value);
extern int func_02037208(int sound, int a, int b, int c);
extern int func_020a978c(char *dst, const char *format, ...);
extern int func_020b3870(int numerator, int denominator);
extern void *func_ov002_022a6324(char *board, int player, int type, int sub);
extern CardView *func_ov002_022b9420(State *self, int id, int fallback, int player, int type);
extern int func_ov002_022b9544(State *self, int side, int frame);
extern void func_ov002_022b3784(LifeDisplay *display, s32 side, int value, int mode);
extern int func_ov002_022bdb88(Effect *effects, int idx, unsigned int params, Vec *from, Vec *to);
extern void func_ov002_021c4c9c(int player, int type, void *stats);
extern int func_ov002_021c7f48(void *stats, int player, int type, int otherPlayer, int otherType);

int func_ov002_022b9da4(State *self) {
    Attack *attack;
    int player;
    int type;
    switch (self->step) {
    case 0: {
        Card *card;
        char *board;
        u32 first;
        int second;
        _Bool mine;
        int theirs;
        int power;
        int id;
        int otherId;
        int j;
        first = data_ov002_022cd3f4.players[0];
        second = data_ov002_022cd3f4.players[1];
        mine = data_ov002_022cd73c.player;
        theirs = 1 - mine;
        board = data_ov002_022d1410;
        if (self->timer < 12)
            break;
        if (first == self->zone.b.player) {
            type = data_ov002_022cd3f4.types[0];
            player = first;
        } else {
            type = data_ov002_022cd3f4.types[1];
            player = second;
        }
        card = func_ov002_022a6324(board, player, type, 0);
        id = card->id;
        CardView *view = func_ov002_022b9420(self, id, 1, player, type);
        if (self->shownId != view->id)
            break;
        self->effect[0] = 20;
        self->effect[1] = 20;
        self->strength[0] = 0;
        self->strength[1] = 0;
        self->sound[0] = 97;
        self->sound[1] = 97;
        power = data_ov002_022cd43c[first].value;
        int i = 0;
        if (power >= 2500)
            i = 2;
        else if (power >= 1300)
            i = 1;
        self->strength[first] = i;
        attack = data_ov002_022cce28;
        for (j = 0; j < 18; j++, attack++) {
            if (attack->kind == view->kind) {
                self->effect[first] = attack->effect;
                self->sound[first] = attack->sounds[self->strength[first]];
                break;
            }
        }
        self->cutIn = func_020211c8(data_020cd460);
        func_0202147c((int *)self->cutIn);
        int flags = 0;
        if (data_ov002_022cd3f4.direct) {
            otherId = 0;
            flags |= 1;
        } else {
            if (first == self->zone.b.player) {
                type = data_ov002_022cd3f4.types[1];
                player = second;
            } else {
                type = data_ov002_022cd3f4.types[0];
                player = first;
            }
            card = func_ov002_022a6324(board, player, type, 0);
            otherId = card->active ? card->id : 0xfe0;
            view = func_ov002_022b9420(self, otherId, 1, player, type);
            i = data_ov002_022cd43c[1 - first].value;
            if (first == self->zone.b.player) {
                if (data_ov002_022cd428[1 - first].value)
                    i = data_ov002_022cd440[1 - first].value;
            }
            if (i >= 2500)
                i = 2;
            else if (i >= 1300)
                i = 1;
            else
                i = 0;
            self->strength[1 - first] = i;
            Attack *reply = data_ov002_022cce28;
            for (j = 0; j < 18; reply++, j++) {
                if (reply->kind == view->kind) {
                    self->effect[1 - first] = reply->effect;
                    self->sound[1 - first] = reply->sounds[self->strength[1 - first]];
                    break;
                }
            }
        }
        for (i = 0; i <= 2; i++) {
            void *part = func_02021660(self->cutIn, 3, i);
            int mask;
            int x = self->pos.x;
            int y = self->pos.y;
            int z = self->pos.z;
            if (i == 2) {
                if (data_ov002_022cd3f4.direct == 0) {
                    mask = 0;
                    if (card->rotated)
                        mask |= 16;
                    func_020216b0(part, 0, mask);
                    func_020216b0(part, 14, view->frame);
                    func_020216b0(part, 15, view->palette);
                    func_020216b0(part, 10, view->scale);
                    func_020216b0(part, 13, view->sub);
                    x += mask & 16 ? view->rotX : view->x;
                    y += mask & 16 ? view->rotY : view->y;
                    z += mask & 16 ? view->rotZ : view->z;
                }
                z -= 23;
                x += self->zone.b.player == data_ov002_022cd73c.player ? 30 : -30;
            } else {
                int mask = 0;
                if (data_ov002_022cd3f4.sides[i].rotated)
                    mask |= 16;
                func_020216b0(part, 0, mask);
                z -= 26;
                x += i == 0 ? -32 : 32;
            }
            func_020216b0(part, 3, x);
            func_020216b0(part, 4, y);
            func_020216b0(part, 5, z);
        }
        {
            int damage[2];
            damage[0] = (u16)self->damage;
            damage[1] = (u16)(self->damage >> 16);
            self->hit[0] = data_ov002_022cd3f4.sides[0].hit || damage[0] > 0 ? 1 : 0;
            self->hit[1] = data_ov002_022cd3f4.sides[1].hit || damage[1] > 0 ? 1 : 0;
            self->answered = self->hit[first];
            if (self->hit[mine])
                flags |= 2;
            if (self->hit[theirs])
                flags |= 4;
            if (first == self->zone.b.player) {
                if (self->hit[first])
                    flags |= 8;
                if (self->hit[1 - first])
                    flags |= 16;
            } else {
                if (self->hit[1 - first])
                    flags |= 8;
                if (self->hit[first])
                    flags |= 16;
            }
            if (!data_ov002_022cd44c[first].value && damage[first] > 0)
                flags |= 32;
            if (!data_ov002_022cd44c[1 - first].value && damage[1 - first] > 0)
                flags |= 64;
        }
        func_02022234(18, flags);
        func_02022234(19, self->zone.b.player != data_ov002_022cd73c.player ? 1 : 0);
        for (i = 0; i < 2; i++) {
            int shown;
            if (self->zone.b.player == data_ov002_022cd73c.player)
                shown = i == 0 ? id : otherId;
            else
                shown = i == 0 ? otherId : id;
            func_020a978c(self->names[i], data_ov002_022ccfd8, shown);
        }
        self->active = 1;
        self->waiting = 0;
        self->tasks[0] = 0;
        self->tasks[1] = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1:
        if (self->timer < 15)
            break;
        data_ov002_022d1af8.visible = 0;
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        int count;
        int n;
        int j;
        int i;
        int first;
        int second;
        int firstType;
        int secondType;
        int side;
        int pass;
        int offset;
        int y;
        int z;
        Zone list[10];
        int types[11];
        int icons[11];
        int stats[11];
        if (self->timer < 33)
            break;
        data_ov002_022d1af8.showLoss = 1;
        first = data_ov002_022cd3f4.players[0];
        second = data_ov002_022cd3f4.players[1];
        firstType = data_ov002_022cd3f4.types[0];
        secondType = data_ov002_022cd3f4.types[1];
        self->supports = func_020211c8(data_020cd040);
        func_0202147c((int *)self->supports);
        n = 0;
        for (i = 5; i <= 9; i++) {
            types[n] = i;
            icons[n] = i + 16;
            n++;
        }
        types[n] = 10;
        icons[n] = 26;
        n++;
        for (i = 0; i <= 4; i++) {
            types[n] = i;
            icons[n] = i + 16;
            n++;
        }
        for (side = 0; side < 2; side++) {
            Zone *entry;
            int base;
            int owner;
            int zone;
            int limit;
            int changed;
            if (side == 0) {
                player = first;
                type = firstType;
            } else {
                player = second;
                type = secondType;
            }
            count = 0;
            func_ov002_021c4c9c(player, type, stats);
            entry = list;
            for (owner = 0, base = 0; owner < 2; base += 15, owner++) {
                for (j = 0; j < n; j++) {
                    Card *card;
                    if (count >= 10)
                        break;
                    zone = types[j];
                    card = func_ov002_022a6324(data_ov002_022d1410, owner, zone, 0);
                    if (!card->active)
                        continue;
                    if (func_ov002_021c7f48(stats, player, type, owner, zone) != 1)
                        continue;
                    entry->b.player = (u16)owner;
                    entry->b.type = (u16)zone;
                    entry->b.sub = (u16)(base + icons[j]);
                    count++;
                    entry++;
                }
            }
            /* sort by the halfword at +4 of each slot, lowest first */
            pass = 0;
            do {
                limit = count - pass - 1;
                changed = 0;
                for (j = 0; j < limit; j++) {
                    if (data_ov002_022cf16c[list[j].b.player & 1].slots[list[j].b.type].f4 > data_ov002_022cf16c[list[j + 1].b.player & 1].slots[list[j + 1].b.type].f4) {
                        u16 swap = list[j].raw;
                        list[j].raw = list[j + 1].raw;
                        list[j + 1].raw = swap;
                        changed = 1;
                    }
                }
                pass++;
            } while (changed);
            for (i = 0; i < 10; i++) {
                if (i < count) {
                    void *part = func_02021660(self->supports, 3, i + side * 10);
                    int x = self->pos.x;
                    y = self->pos.y;
                    z = self->pos.z;
                    if (first == data_ov002_022cd73c.player)
                        x += side == 0 ? -54 : 54;
                    else
                        x += side == 0 ? 54 : -54;
                    if (count <= 5) {
                        offset = i * 16;
                    } else {
                        int share = func_020b3870(i * 80, count);
                        offset = share;
                    }
                    func_020216b0(part, 3, x);
                    func_020216b0(part, 4, y + offset);
                    func_020216b0(part, 5, z - 14);
                    func_020216b0(part, 0, 1);
                    func_020216b0(part, 13, list[i].b.sub);
                }
            }
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3: {
        int sign[2];
        u32 first;
        s32 i;
        int me;
        int second;
        Vec pos[2];
        int done;
        int damage[2];
        first = data_ov002_022cd3f4.players[0];
        me = data_ov002_022cd73c.player;
        second = 1 - first;
        damage[0] = (u16)self->damage;
        damage[1] = (u16)(self->damage >> 16);
        for (i = 0; i < 2; i++) {
            Vec *point = &pos[i];
            if (i == 0)
                sign[i] = first == me ? -1 : 1;
            else
                sign[i] = second == me ? -1 : 1;
            point->x = self->pos.x + sign[i] * 32;
            point->y = 0;
            point->z = self->pos.z - 26;
        }
        if (self->timer == 12)
            func_ov002_022bdb88(data_ov002_022d28fc, self->effect[first], (u16)((u8)self->strength[first] | ((u8)(sign[1] + 1) << 8)), &pos[1], 0);
        if (self->timer == 27 && self->answered)
            func_ov002_022bdb88(data_ov002_022d28fc, self->effect[second], (u16)((u8)self->strength[second] | ((u8)(sign[0] + 1) << 8)), &pos[0], 0);
        if (func_ov002_022b9544(self, first, self->timer - 12))
            func_02037208(self->sound[first], -1, 0, 1);
        if (self->answered) {
            if (func_ov002_022b9544(self, second, self->timer - 27))
                func_02037208(self->sound[second], -1, 0, 1);
        }
        if (self->timer == 15 && !self->hit[second]) {
            Vec *at = &pos[1];
            func_ov002_022bdb88(data_ov002_022d28fc, 19, data_ov002_022cd3f4.direct ? 1 : 0, at, 0);
        }
        if (self->timer == 27)
            func_ov002_022b3784(&data_ov002_022d1af8, second, -damage[second], 4);
        if (self->timer == 42)
            func_ov002_022b3784(&data_ov002_022d1af8, first, -damage[first], 4);
        if (data_ov002_022cd3f4.direct)
            done = self->timer >= 84;
        else
            done = self->timer >= 114;
        if (done) {
            data_ov002_022d1af8.showLoss = 0;
            func_020212cc(self->supports);
            self->supports = 0;
            self->step = 4;
            self->timer = 0;
        }
        break;
    }
    case 4:
        if (self->timer < 21)
            break;
        data_ov002_022d1af8.visible = 1;
        self->step = 5;
        self->timer = 0;
        break;
    case 5:
        if (self->timer < 15)
            break;
        self->step = 6;
        self->timer = 0;
        break;
    case 6:
        func_020212cc(self->cutIn);
        self->cutIn = 0;
        if (data_ov002_022cd3f4.direct || (!data_ov002_022cd3f4.sides[0].hit && !data_ov002_022cd3f4.sides[1].hit)) {
            self->active = 0;
        } else {
            func_02022234(20, 0);
            self->waiting = 1;
        }
        self->delay = 12;
        self->hide = 10;
        self->busy = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
