#include "game/ov002_duel.h"

typedef struct {
    int a;
    int b;
} Small;

extern Small data_ov002_022cd73c;

void func_ov002_022592b8(int arg) {
    data_ov002_022cf16c.selectionKind = arg;
    data_ov002_022cf16c.selectionFilter = 0;
    data_ov002_022cf16c.actionRunning = 0;
    data_ov002_022cf16c.selectionDone = 0;
    data_ov002_022cf16c.selectionPlayer = data_ov002_022cd73c.b;
    data_ov002_022cf16c.selectionCard = 0;
}
