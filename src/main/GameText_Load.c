/* GameText_Load: GameText_Free(); then store two File_Load results to
 * (*gCardData)->f_18 and ->f_1c, reloading the global each time. */

extern void  GameText_Free(void);
extern void *File_Load(void *p, int n, int m);
extern char  data_020c6af4[];
extern char  data_020c6b08[];

typedef struct Ctx0202c070 {
    char  _pad_00[0x18];
    void *f_18;          /* +0x18 */
    void *f_1c;          /* +0x1c */
} Ctx0202c070;

extern Ctx0202c070 *gCardData;

void GameText_Load(int unused0) {
    GameText_Free();
    gCardData->f_18 = File_Load(data_020c6af4, 4, 0);
    gCardData->f_1c = File_Load(data_020c6b08, 4, 0);
}
