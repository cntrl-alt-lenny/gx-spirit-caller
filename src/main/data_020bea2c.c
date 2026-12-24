/* data_020bea2c: the pictures of an animation, one for every four ticks; -1 shows none
 * (func_0202d1d8). Behind them stand the names of the types of monsters; no code that uses these is
 * known. */
extern char data_020c6b90[];    /* "god" */
extern char data_020c6b9c[];    /* "dino" */
extern char data_020c6ba4[];    /* "rock" */
extern char data_020c6bac[];    /* "bird" */
extern char data_020c6bbc[];    /* "aqua" */
extern char data_020c6bc4[];    /* "fish" */
extern char data_020c6bdc[];    /* "plant" */
extern char data_020c6bec[];    /* "angel" */
extern char data_020c6c0c[];    /* "frame" */
extern char data_020c6c2c[];    /* "devil" */
extern char data_020c6c34[];    /* "beast" */
extern char data_020c6c3c[];    /* "beastw" */
extern char data_020c6c4c[];    /* "wizard" */
extern char data_020c6c54[];    /* "dragon" */
extern char data_020c6c5c[];    /* "undead" */
extern char data_020c6c64[];    /* "kairyu" */
extern char data_020c6c6c[];    /* "insect" */
extern char data_020c6c74[];    /* "warrior" */
extern char data_020c6c7c[];    /* "thunder" */
extern char data_020c6c84[];    /* "reptile" */
extern char data_020c6c94[];    /* "machine" */

typedef struct {
    int frames[20];
    const char *types[21];
} FramesAndTypes;

const FramesAndTypes data_020bea2c = {
    { 0, 0, 0, 0, 1, 2, 3, 4, 5, -1, -1, 5, 4, 3, 2, 1, 0, 0, 0, 0 },
    {
        data_020c6c54,
        data_020c6c5c,
        data_020c6c2c,
        data_020c6c0c,
        data_020c6c64,
        data_020c6ba4,
        data_020c6c94,
        data_020c6bc4,
        data_020c6b9c,
        data_020c6c6c,
        data_020c6c34,
        data_020c6c3c,
        data_020c6bdc,
        data_020c6bbc,
        data_020c6c74,
        data_020c6bac,
        data_020c6bec,
        data_020c6c4c,
        data_020c6c7c,
        data_020c6c84,
        data_020c6b90,
    },
};
