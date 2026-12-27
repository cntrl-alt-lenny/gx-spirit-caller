extern int Card_GetLvFamily(int id);

int Card_IsLvMonster(int id) {
    return Card_GetLvFamily(id) > 0;
}
