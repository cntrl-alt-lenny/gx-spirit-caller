/* func_ov002_02263f48: accept on either Ov002_CountActiveCards query, else report
 * 02263e1c(arg0, 0x1481). */
extern int Ov002_CountActiveCards(int code);
extern int func_ov002_02263e1c(void *arg0, int code);

int func_ov002_02263f48(void *arg0) {
    if (Ov002_CountActiveCards(0x148E) != 0)
        return 1;
    if (Ov002_CountActiveCards(0x14DA) != 0)
        return 1;
    return func_ov002_02263e1c(arg0, 0x1481);
}
