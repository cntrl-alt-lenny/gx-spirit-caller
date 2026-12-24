extern int CardData_SetWork(void *a0);
extern void CardData_Load(int a0);
extern int gCardTableLength;
extern unsigned int Card_GetId(int id);
extern int Card_IsToken(int);
extern void Card_Give(int a, int b);
extern void CardData_Free(void);

int Scene_RunGetAllCards(void) {
    char local_buf[0x3c];
    int i;
    int count;

    CardData_SetWork(local_buf);
    CardData_Load(-1);
    count = gCardTableLength;
    for (i = 1; i < count; i++) {
        unsigned int v = Card_GetId(i);
        if (Card_IsToken(v) == 0) {
            Card_Give(v, 1);
        }
    }
    CardData_Free();
    return 1;
}
