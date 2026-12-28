extern unsigned short *File_Load(void *path, int alignment, int group);
extern unsigned short Card_GetIndex(int id);
extern void Task_InvokeLocked(void *block);
extern char gCardPasswordPricePath[];

int Card_GetPasswordPrice(int card) {
    unsigned short *prices = File_Load(gCardPasswordPricePath, 4, 0);
    int index = Card_GetIndex(card);
    unsigned short price = prices[index];

    if (prices != 0) {
        Task_InvokeLocked(prices);
    }
    return price;
}
