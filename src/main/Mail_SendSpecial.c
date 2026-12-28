typedef struct {
    unsigned short entries[12];
} SpecialMailTable;

extern SpecialMailTable gSpecialMailIds;
extern SpecialMailTable gSpecialMailDuelists;
extern void Mail_Add(int id, int value);

void Mail_SendSpecial(int index) {
    SpecialMailTable ids = gSpecialMailIds;
    SpecialMailTable values = gSpecialMailDuelists;

    Mail_Add(ids.entries[index], values.entries[index]);
}
