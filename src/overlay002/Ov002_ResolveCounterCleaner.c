extern char data_ov002_022d016c[];
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int func_ov002_021b9e00(int arg0, int arg1);
extern int func_ov002_021b9e48(int player, int slot);
extern int Ov002_CountMagicReflectorCounters(int a, int b);
extern int Ov002_CountCounters1A90(int a, int b);
extern int Ov002_CountCounters1439(int a, int b);
extern void func_ov002_021d91e0(int a, int b, int c);
extern void func_ov002_021d93e0(int a, int b, int c);
extern void Ov002_QueueChangeCountersByEffect(int a, int b, int c, int d);
int Ov002_ResolveCounterCleaner(int self) {
    int side, j, i, value;
    for (i = 0; i < 2; i++) {
        side = *(int *)(data_ov002_022d016c + 0xcec) ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, side, j)) {
                value = func_ov002_021b9e00(side, j);
                if (value) func_ov002_021d91e0(side, j, -value);
                value = func_ov002_021b9e48(side, j);
                if (value) func_ov002_021d93e0(side, j, -value);
                value = Ov002_CountMagicReflectorCounters(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1513);
                value = Ov002_CountCounters1A90(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1a90);
                value = Ov002_CountCounters1439(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1439);
            }
        }
    }
    return 0;
}


