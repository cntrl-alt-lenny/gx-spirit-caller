#include "../game/ov002_duel.h"

typedef struct {
    int a;
    int b;
} Small;

extern Small data_ov002_022cd65c;

void func_ov002_022591d0(int arg) {
    data_ov002_022cf08c.selectionKind = arg;
    data_ov002_022cf08c.selectionFilter = 0;
    data_ov002_022cf08c.actionRunning = 0;
    data_ov002_022cf08c.selectionDone = 0;
    data_ov002_022cf08c.selectionPlayer = data_ov002_022cd65c.b;
    data_ov002_022cf08c.selectionCard = 0;
}
