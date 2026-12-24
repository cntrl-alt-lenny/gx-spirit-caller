extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int duelist);  /* the number under which the duelist is saved */

/* How often the player has won (0), lost (1) or drawn (2) against a duelist. */
int Duelist_GetRecord(int duelist, int result) {
    char *p = GetSystemWork();
    int saved = Duelist_GetPerson(duelist);
    char *entry = p + (saved - 1) * 24;

    /* The code only matches when `p` is used again here. */
    p = entry + result;
    return *(unsigned char *)(p + 20);
}
