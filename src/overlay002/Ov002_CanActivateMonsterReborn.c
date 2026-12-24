/* Ov002_CanActivateMonsterReborn: bail if Ov002_CountActiveCards(0x12FB) is positive, else forward
 * to
 * 021ff400(arg0, arg1). */
extern int Ov002_CountActiveCards(int code);
extern int func_ov002_021ff400(void *arg0, int arg1);

int Ov002_CanActivateMonsterReborn(void *arg0, int arg1) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    return func_ov002_021ff400(arg0, arg1);
}
