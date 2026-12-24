struct State {
    char pad0[4];
    int f4;
    char pad1[0x60];
    int *f68;
    char pad2[4];
    int *f70;
};
extern void Task_InvokeLocked(void *p);
extern void *Task_PostLocked(int size, int align, int flags);
extern unsigned int Card_GetId(int id);
extern int Card_WasObtained(int a);
extern int func_0202badc(int a);
extern int Card_IsMonster(int x);
extern int Card_IsFusion(int unused0);
extern int Card_IsToken(int unused0);
extern int func_ov002_021afae4(void);
extern int gCardTableLength;
extern char data_ov002_022cdb98[];

void func_ov002_022abf84(struct State *self)
{
    int j;
    int count;
    int out;
    unsigned int card;
    int i;
    if (self->f68 != 0) {
        Task_InvokeLocked(self->f68);
        self->f68 = 0;
    }
    if (self->f70 != 0) {
        Task_InvokeLocked(self->f70);
        self->f70 = 0;
    }
    switch (-self->f4) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        count = gCardTableLength;
        self->f70 = Task_PostLocked((count * 4), 4, 0);
        break;
    default:
        self->f68 = Task_PostLocked((func_ov002_021afae4() * 4), 4, 0);
        for (j = 0; j < func_ov002_021afae4(); j++) {
            self->f68[j] = j;
        }
        return;
    }
    out = 0;
    switch (-self->f4) {
    case 0x4b: {
        int i;
        unsigned int card;
        for (i = 1; i < count; i++) {
            card = Card_GetId(i);
            if (Card_IsToken(card) == 0 &&
                (Card_WasObtained(card) != 0 || func_0202badc(card) != 0)) {
                self->f70[out++] = card;
            }
        }
        break;
    }
    case 0x4c: {
        int i;
        unsigned int card;
        for (i = 1; i < count; i++) {
            card = Card_GetId(i);
            if (Card_IsToken(card) == 0 && Card_IsFusion(card) == 0 &&
                (Card_WasObtained(card) != 0 || func_0202badc(card) != 0)) {
                self->f70[out++] = card;
            }
        }
        break;
    }
    case 0x4d: {
        int i;
        unsigned int card;
        for (i = 1; i < count; i++) {
            card = Card_GetId(i);
            if (Card_IsMonster(card) != 0 && Card_IsToken(card) == 0 && Card_IsFusion(card) == 0 &&
                (Card_WasObtained(card) != 0 || func_0202badc(card) != 0)) {
                self->f70[out++] = card;
            }
        }
        break;
    }
    }
    *(int *)(data_ov002_022cdb98 + 0xc) = out;
}





