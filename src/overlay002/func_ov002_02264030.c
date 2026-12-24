/* func_ov002_02264030: accept on either Ov002_CountActiveCards query, else report
 * 02263f04(arg0, 0x1481). */
extern int Ov002_CountActiveCards(int code);
extern int func_ov002_02263f04(void *arg0, int code);

int func_ov002_02264030(void *arg0) {
    if (Ov002_CountActiveCards(0x148E) != 0)
        return 1;
    if (Ov002_CountActiveCards(0x14DA) != 0)
        return 1;
    return func_ov002_02263f04(arg0, 0x1481);
}
