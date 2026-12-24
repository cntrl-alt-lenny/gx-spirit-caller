extern int Duelist_GetPerson(int x);
extern void Card_GiveWithData(void *arg0, void *arg1);
typedef struct {
    char pad[0xa74];
    unsigned int flags;
} State;
extern State gSave;
extern const unsigned short data_020b5a42[];

void Spirit_Obtain(int x) {
    int n = Duelist_GetPerson(x) - 0x44;
    gSave.flags |= 1 << n;
    Card_GiveWithData(data_020b5a42[n], 1);
}

