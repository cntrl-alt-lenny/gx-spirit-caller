/* Require a face-up 0x1a77 before calling Ov002_ResolveSummonNamedListChoice. */
extern int Ov002_CountFaceUpCards(int code);
extern int Ov002_ResolveSummonNamedListChoice(void *effect, int previous);

int Ov002_ResolveChrysalisDolphin(void *arg0, int arg1) {
    if (Ov002_CountFaceUpCards(0x1A77) == 0)
        return 0;
    return Ov002_ResolveSummonNamedListChoice(arg0, arg1);
}
