/* Ov006_AskToFinishDeck: choose a result mode for obj based on a global counter
 * and a probe; write the (mode,arg,handle) triple at obj+0x88. */
extern int  Ov006_FindCardOverLimit(void *p);
extern char data_ov006_02257428[];
extern char gOv006_CardStore[];
int Ov006_AskToFinishDeck(int *obj) {
    char *p = gOv006_CardStore;
    int n = *(unsigned short *)(data_ov006_02257428 + 108);
    if (n < 40) {
        obj[34] = 6;
        obj[35] = 2;
        obj[36] = 0;
        return 0;
    }
    {
        int r = Ov006_FindCardOverLimit(p);
        if (r != 0) {
            obj[34] = 6;
            obj[35] = 1;
            obj[36] = r;
            return 0;
        }
    }
    obj[34] = 6;
    obj[35] = 23;
    obj[36] = 0;
    return 1;
}
