extern int Ov002_CountActiveCards(int a);
extern int Ov002_CountFreeMonsterZonesUncapped(int a);
extern int func_ov002_021c37e4(int a, int b);
extern int Ov002_CountEnabledSpellTrapsCounterAtLeast(int a, int b, int c);

int func_ov002_0226e90c(int a, int b) {
    if (Ov002_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesUncapped(a) == 0) {
        goto fail;
    }
    {
        int r = func_ov002_021c37e4(a, b);

        if (r < 5) {
            goto fail;
        }

        {
            int c = (r >= 7) ? 1 : 0;

            c += 1;

            return Ov002_CountEnabledSpellTrapsCounterAtLeast(a, 0x19b2, c) > 0 ? 1 : 0;
        }
    }

fail:
    return 0;
}
