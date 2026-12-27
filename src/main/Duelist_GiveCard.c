extern char *GetSystemWork(void);
extern int Duelist_PickCard(int duelist);
extern void Card_GiveWithData(int card, int count);
extern int Duelist_IsFirstMeeting(int duelist);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

typedef struct {
    void *script;
    char pad[0x14];
    unsigned int card : 16;
    unsigned int flags : 16;
} CardReward;

void Duelist_GiveCard(CardReward *reward, int duelist) {
    int extra;
    int chapter;
    int part;

    GetSystemWork();
    reward->card = Duelist_PickCard(duelist);
    Card_GiveWithData(reward->card, 1);
    if (duelist != 0x2f) {
        extra = 0;
    } else {
        extra = Duelist_IsFirstMeeting(duelist);
    }
    chapter = Story_GetChapter();
    part = Story_GetPart();
    reward->script = Ov000_LoadScript(chapter, part, duelist, extra + 10);
}
