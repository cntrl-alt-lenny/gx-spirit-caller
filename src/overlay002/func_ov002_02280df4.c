typedef unsigned short u16;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
struct Card { unsigned int id:13; unsigned int rest:19; };
struct Slot { struct Card card; char pad4[4]; u16 live; char padA[10]; };
struct Player { char pad[0x30]; struct Slot slots[5]; char tail[0x7d4]; };
extern char data_ov002_022cf16c[];
extern unsigned int func_0202b878(int id);
/* Original callers consume r0; the existing void definition loses this result. */
extern int func_ov002_021b30ac(int arg0, int arg1, int arg2);
extern int func_ov002_021b9ecc(int, int);
extern int func_ov002_021be4a0(int, int, int);
extern int func_ov002_021c10e8(int, int, int);
extern int func_ov002_021c1a2c(int, int, int);
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c8470(int a, int b);
extern int func_ov002_021e8a18(void *self, int player, int idx);

int func_ov002_02280df4(Card021c1e44 *self, int player, int exclude, int fallback) {
    int best = -1;
    int max = -1;
    int i;
    int score;

    for (i = 0; i < 5; i++) {
        if (i == exclude) continue;
        if (!((struct Player *)data_ov002_022cf16c)[player & 1].slots[i].card.id) continue;
        if (!((struct Player *)data_ov002_022cf16c)[player & 1].slots[i].live) continue;
        if (!func_ov002_021e8a18(self, player, i)) continue;
        score = func_ov002_021c8470(player, i);
        if (player != func_ov002_021c10e8(player, i, 1)) continue;
        if (!func_ov002_021be4a0(player, i, 1)) continue;
        switch (self->f0) {
        case 0x165d:
            score -= 1000;
            if (score < 1000) score = -1;
            break;
        case 0x1661:
        case 0x1318:
            score -= 500;
            if (score < 1500) score = -1;
            break;
        case 0x1841:
            score = 0x10000 - score;
            break;
        case 0x1322:
            if (!func_ov002_021c1a2c(player, i, self->f0)) score = -1;
            break;
        case 0x143a:
            if (func_ov002_021b9ecc(player, i) != 0x1439) score = -1;
            score += 1000;
            break;
        }
        if (func_ov002_021c1e44(self, player, i)) score = -1;
        switch (func_ov002_021b9ecc(player, i)) {
        case 0xff8:
        case 0x112d:
            if (self->f0 == 0x1238) return i;
            break;
        case 0x1193:
        case 0x186b:
        case 0x186c:
            score += 500;
            break;
        case 0x13c3:
            switch (self->f0) {
            case 0x150c: break;
            case 0x1514: score += 500; break;
            default: score = -1; break;
            }
            break;
        case 0x1596:
            score = -1;
            break;
        }
        if (func_0202b878(self->f0) != 0x17) {
            if (func_ov002_021b30ac(player, i, 0x1660)) score = -1;
        }
        if (max < score) {
            max = score;
            best = i;
        }
    }
    if (fallback && best == -1) {
        for (i = 0; i < 5; i++) {
            if (i == exclude) continue;
            if (!((struct Player *)data_ov002_022cf16c)[player & 1].slots[i].card.id) continue;
            if (!((struct Player *)data_ov002_022cf16c)[player & 1].slots[i].live) continue;
            if (func_ov002_021e8a18(self, player, i)) return i;
        }
    }
    return best;
}
