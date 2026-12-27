extern int Card_IsElementalHero(int id);
extern int Card_IsDestinyHero(int id);

int Card_IsElementalOrDestinyHero(int id) {
    if (Card_IsElementalHero(id) != 0) {
        return 1;
    }
    return Card_IsDestinyHero(id);
}
