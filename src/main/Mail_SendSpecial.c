typedef struct {
    unsigned short entries[12];
} SpecialMailTable;

extern SpecialMailTable data_020b4794;
extern SpecialMailTable data_020b477c;
extern void Mail_Add(int id, int value);

void Mail_SendSpecial(int index) {
    SpecialMailTable ids = data_020b4794;
    SpecialMailTable values = data_020b477c;

    Mail_Add(ids.entries[index], values.entries[index]);
}
