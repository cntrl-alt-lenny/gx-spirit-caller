/* MonsterPicture_LoadIndex: MonsterPicture_FreeIndex(); store File_Load(&tbl,4,0) at *(global->f8). */
extern char data_020c6a78[];
extern char gCardData[];
extern void MonsterPicture_FreeIndex(void);
extern int File_Load(void *, int, int);
void MonsterPicture_LoadIndex(void){
    int r;
    MonsterPicture_FreeIndex();
    r = File_Load(data_020c6a78, 4, 0);
    *(*(int **)(gCardData + 8)) = r;
}
