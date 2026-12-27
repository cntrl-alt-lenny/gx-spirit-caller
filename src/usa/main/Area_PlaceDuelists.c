extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int duelist);
extern void Area_PickDuelists(int category, int, void *out, int *count);
struct Candidate {
    unsigned id : 16;
    unsigned rest : 16;
};
struct Entry {
    unsigned pad[2];
    unsigned area : 8;
    unsigned flag : 1;
    unsigned duelist : 8;
    unsigned rest : 15;
    unsigned tail[3];
};
struct Total {
    unsigned count : 8;
    unsigned rest : 24;
};

void Area_PlaceDuelists(int area) {
    char *sys = GetSystemWork();
    int count = 0;
    struct Candidate candidates[16];
    int i;

    Area_PickDuelists(area, 1, candidates, &count);
    for (i = 0; i < count; i++) {
        struct Entry *entry = &((struct Entry *)sys)[Duelist_GetPerson(candidates[i].id) - 1];

        entry->area = area;
        entry->duelist = candidates[i].id;
    }
    ((struct Total *)(sys + 0x8f8))->count += count;
}
