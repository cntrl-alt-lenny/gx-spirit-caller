typedef struct {
    unsigned int chapter : 8;
    unsigned int part : 4;
    unsigned int duelist : 8;
    unsigned int spot : 4;
    unsigned int : 8;
} DuelistSpot;

extern DuelistSpot data_020c590c[1];
extern int Story_GetChapter(void);
extern int Story_GetPart(void);

DuelistSpot *DuelistSpot_Find(int duelist) {
    int chapter = Story_GetChapter();
    int part = Story_GetPart();
    unsigned int i;
    DuelistSpot *entry = data_020c590c;

    for (i = 0; i < 1; i++, entry++) {
        if (entry->chapter == chapter && entry->part == part && entry->duelist == duelist) {
            return entry;
        }
    }
    return 0;
}
