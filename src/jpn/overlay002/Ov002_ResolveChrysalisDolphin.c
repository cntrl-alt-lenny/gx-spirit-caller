/* Ov002_ResolveChrysalisDolphin: require Ov002_CountFaceUpCards(0x1A77), then forward to 02211a74.
 * */
extern int Ov002_CountFaceUpCards(int code);
extern int func_ov002_02211a74(void *arg0, int arg1);

int Ov002_ResolveChrysalisDolphin(void *arg0, int arg1) {
    if (Ov002_CountFaceUpCards(0x1A77) == 0)
        return 0;
    return func_ov002_02211a74(arg0, arg1);
}
