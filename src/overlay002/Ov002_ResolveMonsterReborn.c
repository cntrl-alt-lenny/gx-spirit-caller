/* Ov002_ResolveMonsterReborn: bail if Ov002_CountActiveCards(0x12FB) is positive, else run
 * 0220e650(arg0). */
extern int Ov002_CountActiveCards(int code);
extern int func_ov002_0220e650(void *arg0);

int Ov002_ResolveMonsterReborn(void *arg0) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    func_ov002_0220e650(arg0);
    return 0;
}
