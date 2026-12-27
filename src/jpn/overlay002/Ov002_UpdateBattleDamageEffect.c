#include "../game/ov002_animation.h"
#include "game/ov002_ai_cards.h"
#include <runtime/stdio.h>
#include "../game/ov002_battle.h"

typedef struct { int key, val, pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
typedef struct {
    short id;
    short frame, palette;
    short x, y, z;              /* offset of an upright card */
    short rotX, rotY, rotZ;     /* offset of a rotated card */
    short scale, pad14;
    u8 kind, sub;
} CardView;
/* Interior labels for mode, attack, defence and destruction in each battle record. */
typedef struct { int value; char pad4[52]; } SideField;

extern struct { int mode, player; } data_ov002_022cd65c;
extern SideField data_ov002_022cd348[], data_ov002_022cd35c[], data_ov002_022cd360[],
        data_ov002_022cd36c[];
extern char data_ov002_022d1330[], data_ov002_022ccee4[];
extern unsigned int data_020cd380[], data_020ccf60[];

extern void *Script_Open(unsigned int *script);
extern int Script_Start(int *script);
extern int Script_Close(void *slot);
extern void *Script_FindObject(Obj *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern CardView *Ov002_GetCardViewInfo(Ov002Animation *self, int id, int allowFallback, int player,
        int slot);
extern int Ov002_IsBattleSoundTick(Ov002Animation *effects, int side, int frame);
extern void Ov002_StartLifePointChange(Ov002DuelStatus *self, signed long side, int delta,
        int mode);
extern void Ov002_ComputeCardStats(int player, int slot, void *ctx);
extern int func_ov002_021c7e68(void *ctx, int side, int slot, int other, int index);

/* Both damage amounts arrive in one word, with player zero in the low half.
 * The original code needs long and _Bool for the player calculations to match. */
int Ov002_UpdateBattleDamageEffect(Ov002Animation *self) {
    Ov002AttackAnimation *attack;
    int player;
    int slot;

    switch (self->step) {
    case 0: {
        Ov002BoardCard *card;
        char *board;
        unsigned long attacker;
        int defender;
        _Bool mine;
        int theirs;
        int power;
        int firstId;
        int secondId;
        int j;
        attacker = BATTLE.player;
        defender = BATTLE.other;
        mine = data_ov002_022cd65c.player;
        theirs = 1 - mine;
        board = data_ov002_022d1330;
        if (self->timer < 12) {
            break;
        }
        if (attacker == self->selected.player) {
            slot = BATTLE.slot;
            player = attacker;
        } else {
            slot = BATTLE.otherSlot;
            player = defender;
        }
        card = Ov002_FetchBoardCardEntry(board, player, slot, 0);
        firstId = card->cardId;
        CardView *view = Ov002_GetCardViewInfo(self, firstId, 1, player, slot);
        if (self->shownId != view->id) {
            break;
        }
        self->effect[0] = 20;
        self->effect[1] = 20;
        self->strength[0] = 0;
        self->strength[1] = 0;
        self->sound[0] = 97;
        self->sound[1] = 97;
        power = data_ov002_022cd35c[attacker].value;
        int i = 0;
        if (power >= 2500) {
            i = 2;
        } else if (power >= 1300) {
            i = 1;
        }
        self->strength[attacker] = i;
        attack = data_ov002_022ccd34;
        for (j = 0; j < BATTLE_SOUND_ROWS; j++, attack++) {
            if (attack->kind == view->kind) {
                self->effect[attacker] = attack->effectId;
                self->sound[attacker] = attack->sounds[self->strength[attacker]];
                break;
            }
        }
        self->cutIn = Script_Open(data_020cd380);
        Script_Start((int *)self->cutIn);
        int flags = 0;
        if (BATTLE.direct) {
            secondId = 0;
            flags |= 1;
        } else {
            if (attacker == self->selected.player) {
                slot = BATTLE.otherSlot;
                player = defender;
            } else {
                slot = BATTLE.slot;
                player = attacker;
            }
            card = Ov002_FetchBoardCardEntry(board, player, slot, 0);
            secondId = card->active ? card->cardId : KURIBOH;
            view = Ov002_GetCardViewInfo(self, secondId, 1, player, slot);
            i = data_ov002_022cd35c[1 - attacker].value;
            if (attacker == self->selected.player) {
                if (data_ov002_022cd348[1 - attacker].value) {
                    i = data_ov002_022cd360[1 - attacker].value;
                }
            }
            if (i >= 2500) {
                i = 2;
            } else if (i >= 1300) {
                i = 1;
            } else {
                i = 0;
            }
            self->strength[1 - attacker] = i;
            Ov002AttackAnimation *reply = data_ov002_022ccd34;
            for (j = 0; j < BATTLE_SOUND_ROWS; reply++, j++) {
                if (reply->kind == view->kind) {
                    self->effect[1 - attacker] = reply->effectId;
                    self->sound[1 - attacker] = reply->sounds[self->strength[1 - attacker]];
                    break;
                }
            }
        }
        for (i = 0; i <= 2; i++) {
            void *part = Script_FindObject(self->cutIn, 3, i);
            int mask;
            int x = self->position.x;
            int y = self->position.y;
            int z = self->position.z;
            if (i == 2) {
                if (BATTLE.direct == 0) {
                    mask = 0;
                    if (card->location.battlePosition) {
                        mask |= 16;
                    }
                    ScriptObject_SetValue(part, 0, mask);
                    ScriptObject_SetValue(part, 14, view->frame);
                    ScriptObject_SetValue(part, 15, view->palette);
                    ScriptObject_SetValue(part, 10, view->scale);
                    ScriptObject_SetValue(part, 13, view->sub);
                    x += mask & 16 ? view->rotX : view->x;
                    y += mask & 16 ? view->rotY : view->y;
                    z += mask & 16 ? view->rotZ : view->z;
                }
                z -= 23;
                x += self->selected.player == data_ov002_022cd65c.player ? 30 : -30;
            } else {
                int mask = 0;
                if (BATTLE.sides[i].mode) {
                    mask |= 16;
                }
                ScriptObject_SetValue(part, 0, mask);
                z -= 26;
                x += i == 0 ? -32 : 32;
            }
            ScriptObject_SetValue(part, 3, x);
            ScriptObject_SetValue(part, 4, y);
            ScriptObject_SetValue(part, 5, z);
        }
        {
            int damage[2];
            damage[0] = (u16)self->packed;
            damage[1] = (u16)(self->packed >> 16);
            self->hit[0] = BATTLE.sides[0].destroy || damage[0] > 0;
            self->hit[1] = BATTLE.sides[1].destroy || damage[1] > 0;
            self->returnHit = self->hit[attacker];
            if (self->hit[mine]) {
                flags |= 2;
            }
            if (self->hit[theirs]) {
                flags |= 4;
            }
            if (attacker == self->selected.player) {
                if (self->hit[attacker]) {
                    flags |= 8;
                }
                if (self->hit[1 - attacker]) {
                    flags |= 16;
                }
            } else {
                if (self->hit[1 - attacker]) {
                    flags |= 8;
                }
                if (self->hit[attacker]) {
                    flags |= 16;
                }
            }
            if (!data_ov002_022cd36c[attacker].value && damage[attacker] > 0) {
                flags |= 32;
            }
            if (!data_ov002_022cd36c[1 - attacker].value && damage[1 - attacker] > 0) {
                flags |= 64;
            }
        }
        Script_SetSharedValue(18, flags);
        Script_SetSharedValue(19, self->selected.player != data_ov002_022cd65c.player ? 1 : 0);
        for (i = 0; i < 2; i++) {
            int shown;
            if (self->selected.player == data_ov002_022cd65c.player) {
                shown = i == 0 ? firstId : secondId;
            } else {
                shown = i == 0 ? secondId : firstId;
            }
            sprintf(self->battle[i].path, data_ov002_022ccee4, shown);
        }
        self->battleActive = 1;
        self->waiting = 0;
        self->tasks[0] = 0;
        self->tasks[1] = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1:
        if (self->timer < 15) {
            break;
        }
        data_ov002_022d1a18.visible = 0;
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        int count;
        int n;
        int j;
        int i;
        int attacker;
        int defender;
        int attackerSlot;
        int defenderSlot;
        int side;
        int pass;
        int offset;
        int y;
        int z;
        Ov002Selection list[10];
        int types[11];
        int icons[11];
        int stats[11];
        if (self->timer < 33) {
            break;
        }
        data_ov002_022d1a18.unk60 = 1;
        attacker = BATTLE.player;
        defender = BATTLE.other;
        attackerSlot = BATTLE.slot;
        defenderSlot = BATTLE.otherSlot;
        self->supports = Script_Open(data_020ccf60);
        Script_Start((int *)self->supports);
        n = 0;
        for (i = FIRST_BACK_ROW; i <= FIELD_SLOT - 1; i++) {
            types[n] = i;
            icons[n] = i + 16;
            n++;
        }
        types[n] = FIELD_SLOT;
        icons[n] = 26;
        n++;
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            types[n] = i;
            icons[n] = i + 16;
            n++;
        }
        for (side = 0; side < 2; side++) {
            Ov002Selection *entry;
            int base;
            int owner;
            int zone;
            int limit;
            int changed;
            if (side == 0) {
                player = attacker;
                slot = attackerSlot;
            } else {
                player = defender;
                slot = defenderSlot;
            }
            count = 0;
            Ov002_ComputeCardStats(player, slot, stats);
            entry = list;
            for (owner = 0, base = 0; owner < 2; base += 15, owner++) {
                for (j = 0; j < n; j++) {
                    Ov002BoardCard *card;
                    if (count >= 10) {
                        break;
                    }
                    zone = types[j];
                    card = Ov002_FetchBoardCardEntry(data_ov002_022d1330, owner, zone, 0);
                    if (!card->active) {
                        continue;
                    }
                    if (func_ov002_021c7e68(stats, player, slot, owner, zone) != 1) {
                        continue;
                    }
                    entry->location.player = owner;
                    entry->location.area = zone;
                    entry->location.index = base + icons[j];
                    count++;
                    entry++;
                }
            }
            /* Show supporting cards in placement order. */
            pass = 0;
            do {
                limit = count - pass - 1;
                changed = 0;
                for (j = 0; j < limit; j++) {
                    if (DUEL.players[list[j].location.player &
                            1].slots[list[j].location.area].serial > DUEL.players[list[j +
                            1].location.player & 1].slots[list[j + 1].location.area].serial) {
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
                    void *part = Script_FindObject(self->supports, 3, i + side * 10);
                    int x = self->position.x;
                    y = self->position.y;
                    z = self->position.z;
                    if (attacker == data_ov002_022cd65c.player) {
                        x += side == 0 ? -54 : 54;
                    } else {
                        x += side == 0 ? 54 : -54;
                    }
                    if (count <= 5) {
                        offset = i * 16;
                    } else {
                        offset = i * 80;
                        offset /= count;
                    }
                    ScriptObject_SetValue(part, 3, x);
                    ScriptObject_SetValue(part, 4, y + offset);
                    ScriptObject_SetValue(part, 5, z - 14);
                    ScriptObject_SetValue(part, 0, 1);
                    ScriptObject_SetValue(part, 13, list[i].location.index);
                }
            }
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3: {
        int sign[2];
        unsigned long attacker;
        signed long i;
        int me;
        int defender;
        Ov002EffectPoint position[2];
        int done;
        int damage[2];
        attacker = BATTLE.player;
        me = data_ov002_022cd65c.player;
        defender = 1 - attacker;
        damage[0] = (u16)self->packed;
        damage[1] = (u16)(self->packed >> 16);
        for (i = 0; i < 2; i++) {
            Ov002EffectPoint *point = &position[i];
            if (i == 0) {
                sign[i] = attacker == me ? -1 : 1;
            } else {
                sign[i] = defender == me ? -1 : 1;
            }
            point->x = self->position.x + sign[i] * 32;
            point->y = 0;
            point->z = self->position.z - 26;
        }
        if (self->timer == 12) {
            Ov002_StartSpriteEffect(data_ov002_022d281c, self->effect[attacker],
                    (u16)((u8)self->strength[attacker] | ((u8)(sign[1] + 1) << 8)), &position[1],
                    0);
        }
        if (self->timer == 27 && self->returnHit) {
            Ov002_StartSpriteEffect(data_ov002_022d281c, self->effect[defender],
                    (u16)((u8)self->strength[defender] | ((u8)(sign[0] + 1) << 8)), &position[0],
                    0);
        }
        if (Ov002_IsBattleSoundTick(self, attacker, self->timer - 12)) {
            Sound_PlayEffect(self->sound[attacker], -1, 0, 1);
        }
        if (self->returnHit) {
            if (Ov002_IsBattleSoundTick(self, defender, self->timer - 27)) {
                Sound_PlayEffect(self->sound[defender], -1, 0, 1);
            }
        }
        if (self->timer == 15 && !self->hit[defender]) {
            Ov002EffectPoint *at = &position[1];
            Ov002_StartSpriteEffect(data_ov002_022d281c, 19, BATTLE.direct ? 1 : 0, at, 0);
        }
        if (self->timer == 27) {
            Ov002_StartLifePointChange(&data_ov002_022d1a18, defender, -damage[defender], 4);
        }
        if (self->timer == 42) {
            Ov002_StartLifePointChange(&data_ov002_022d1a18, attacker, -damage[attacker], 4);
        }
        if (BATTLE.direct) {
            done = self->timer >= 84;
        } else {
            done = self->timer >= 114;
        }
        if (done) {
            data_ov002_022d1a18.unk60 = 0;
            Script_Close(self->supports);
            self->supports = 0;
            self->step = 4;
            self->timer = 0;
        }
        break;
    }
    case 4:
        if (self->timer < 21) {
            break;
        }
        data_ov002_022d1a18.visible = 1;
        self->step = 5;
        self->timer = 0;
        break;
    case 5:
        if (self->timer < 15) {
            break;
        }
        self->step = 6;
        self->timer = 0;
        break;
    case 6:
        Script_Close(self->cutIn);
        self->cutIn = 0;
        if (BATTLE.direct || (!BATTLE.sides[0].destroy && !BATTLE.sides[1].destroy)) {
            self->battleActive = 0;
        } else {
            Script_SetSharedValue(20, 0);
            self->waiting = 1;
        }
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->hideTicks = 10;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer++;
    return 1;
}
