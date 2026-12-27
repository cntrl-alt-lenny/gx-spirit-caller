extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_TryDestroySlot(void *self, int player, int idx);

int Ov002_TryDestroyFirstTarget(void *self) {
    int buf;
    unsigned short half;
    int b0, b1;
    if (Ov002_IsTargetStillThere(self, 0, &buf) == 0) goto fail;
    half = (unsigned short)buf;
    b0 = buf & 0xff;
    b1 = (half >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(self, b0, b1) == 0) goto fail;
    if (Ov002_TryDestroySlot(self, b0, b1) != 0) return 1;
fail:
    return 0;
}
