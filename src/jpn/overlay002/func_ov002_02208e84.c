/* func_ov002_02208e84: if either player has Ov002_CountFaceUpMonstersOfAttribute(player, 6),
 * forward to
 * 0220727c(arg0, arg1); else 0. */
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int func_ov002_0220727c(void *arg0, int arg1);

int func_ov002_02208e84(void *arg0, int arg1) {
    if (Ov002_CountFaceUpMonstersOfAttribute(0, 6) != 0 || Ov002_CountFaceUpMonstersOfAttribute(1, 6) != 0)
        return func_ov002_0220727c(arg0, arg1);
    return 0;
}
