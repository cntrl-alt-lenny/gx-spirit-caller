extern char *Duelist_GetNameVariant(int duelist, int shortName);

char *Duelist_GetShortName(int duelist) {
    return Duelist_GetNameVariant(duelist, 1);
}
