typedef struct {
    char pad_00[0xc];
    unsigned char field_c;
} data_021a9850_t;
extern data_021a9850_t data_021a9770;

extern int Mb_SelectGameInfo(void);
extern void Mb_StartGameInfoFragments(void);
extern void Mb_SendGameInfoFragment(int gameGroup, unsigned short groupId, unsigned char flags);
extern void Mb_RestartRosterUpdate(void);
extern void Mb_SendGameInfoUpdate(int gameGroup, unsigned short groupId, unsigned char flags);

void Mb_UpdateGameInfo(int gameGroup, unsigned short groupId, unsigned char flags) {
    int r;

    for (;;) {
        switch (data_021a9770.field_c) {
        case 0:
        case 1:
            r = Mb_SelectGameInfo();
            if (r == 0) {
                return;
            }
            break;
        case 2:
            Mb_StartGameInfoFragments();
            break;
        case 3:
            Mb_SendGameInfoFragment(gameGroup, groupId, flags);
            return;
        case 4:
            Mb_RestartRosterUpdate();
            break;
        case 5:
            Mb_SendGameInfoUpdate(gameGroup, groupId, flags);
            return;
        case 6:
        default:
            break;
        }
    }
}
