struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

typedef struct {
    unsigned char ids[38];
} IdList;

extern const IdList gPlayerTitleRequiredPeople;
extern int PlayerTitle_IsUnlocked(int title);
extern void PlayerTitle_Unlock(int title);
extern int Duelist_GetForPerson(int person);
extern int Duelist_GetRecord(int duelist, int result);

void PlayerTitle_CheckDuelists(int id) {
    IdList people;
    unsigned int i;

    GetSystemWork();
    people = gPlayerTitleRequiredPeople;
    if (PlayerTitle_IsUnlocked(0x18) != 0) {
        return;
    }
    {
        int result = 0;
        unsigned char *person = people.ids;

        for (i = 0; i < sizeof(people.ids); i++, person++) {
            if (Duelist_GetRecord(Duelist_GetForPerson(*person), result) == 0) {
                return;
            }
        }
    }
    PlayerTitle_Unlock(0x18);
}
