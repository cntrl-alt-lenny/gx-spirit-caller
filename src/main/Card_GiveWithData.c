typedef struct {
    char pad[0x4];
    unsigned int field4 : 3;
    unsigned int pad2 : 29;
} Data02104f4c_18a84;

extern Data02104f4c_18a84 gSave;
extern void CardData_Load(unsigned int);
extern void Card_Give(void *, void *);
extern void CardData_Free(void);

void Card_GiveWithData(void *arg0, void *arg1) {
    CardData_Load(gSave.field4);
    Card_Give(arg0, arg1);
    CardData_Free();
}
