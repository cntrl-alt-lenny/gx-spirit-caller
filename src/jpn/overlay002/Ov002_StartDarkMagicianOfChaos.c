/* Ov002_StartDarkMagicianOfChaos: return -1 if 021ff410(arg0, arg1) fails, else forward
 * to 021f4994. */
extern int func_ov002_021ff410(void *arg0, int arg1);
extern int func_ov002_021f4994(void *arg0, int arg1);

int Ov002_StartDarkMagicianOfChaos(void *arg0, int arg1) {
    if (func_ov002_021ff410(arg0, arg1) == 0)
        return -1;
    return func_ov002_021f4994(arg0, arg1);
}
