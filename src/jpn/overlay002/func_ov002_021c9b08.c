/* func_ov002_021c9b08: false if Ov002_IsCardProhibited rejects arg1; else whether
 * player (arg0&1)'s cf08c counter exceeds Ov002_CountActiveCards(0x132c) * 500. */
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_CountActiveCards(int id);
extern int data_ov002_022cf08c[];
int func_ov002_021c9b08(int arg0, int arg1) {
    if (Ov002_IsCardProhibited(arg1, -1) != 0)
        return 0;
    return *(int *)((char *)data_ov002_022cf08c + (arg0 & 1) * 0x868) >
           Ov002_CountActiveCards(0x132c) * 500;
}
