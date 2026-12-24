extern int Ov002_CountActiveCards(int);
extern void Ov002_QueueReverseDecks(int arg0);
extern unsigned char data_ov002_022d016c[];

int func_ov002_02256108(void)
{
    int active = Ov002_CountActiveCards(0x1510) > 0;
    if (active == ((*(unsigned int *)(data_ov002_022d016c + 0xd0) >> 2) & 1)) {
        return 0;
    }
    Ov002_QueueReverseDecks(active);
    return 1;
}
