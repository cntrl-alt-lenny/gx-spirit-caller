#include "ov002_core.h"

extern char data_ov002_022d0250[];
extern int  Ov002_CanAttackMonster(int a, int b, int c, int d, int e);

typedef struct {
    int header0;
    int header4;
    int computedArr[5];
    int tableArr[5];
    int resultArr[5];
} OutSelf;

void Ov002_SaveAttackChoices(void *selfPtr) {
    OutSelf *self = selfPtr;
    int i;
    unsigned int rowVal;
    unsigned int computed;
    unsigned int tableVal;
    unsigned char *row;

    row = data_ov002_022cf16c + (*(int *)(gOv002_Battle) & 1) * 0x868 + 0x30;
    row = row + *(int *)(gOv002_Battle + 0x1c) * 20;
    rowVal = *(unsigned int *)row;
    computed = ((rowVal << 2) >> 24) * 2 + ((rowVal << 18) >> 31);
    self->header0 = computed;
    tableVal = *(unsigned short *)(data_ov002_022d0250 + computed * 4);
    self->header4 = (tableVal << 17) >> 30;

    for (i = 0; i < 5; i++) {
        row = data_ov002_022cf16c + (*(int *)(gOv002_Battle + 0x4) & 1) * 0x868 + 0x30;
        row = row + i * 20;
        rowVal = *(unsigned int *)row;
        computed = ((rowVal << 2) >> 24) * 2 + ((rowVal << 18) >> 31);
        self->computedArr[i] = computed;
        tableVal = *(unsigned short *)(data_ov002_022d0250 + computed * 4);
        self->tableArr[i] = (tableVal << 17) >> 30;
        self->resultArr[i] = Ov002_CanAttackMonster(
            *(int *)(gOv002_Battle), *(int *)(gOv002_Battle + 0x1c),
            *(int *)(gOv002_Battle + 0x4), i, 0);
    }
}
