/* Each 5000 points spent earns one present. Clerks two and three share a counter. */
extern char data_02105f4c[];
extern char *GetSystemWork(void);
extern int Store_GetClerk(void);

int Store_GetPresentCount(void) {
    GetSystemWork();
    switch (Store_GetClerk()) {
    case 1:
        return *(unsigned int *)(data_02105f4c + 0x854) / 5000U;
    case 2:
    case 3:
        return *(unsigned int *)(data_02105f4c + 0x858) / 5000U;
    default:
        return 0;
    }
}
