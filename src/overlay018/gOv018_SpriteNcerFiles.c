/* Part of the table of sprite files (gOv018_SpriteNcgrFiles in ov018_core.h): twelve paths from the
 * first ncer on. The two functions in the list are paths of overlay 18 too: data_ov018_021ad3e8
 * and gOv018_SpriteNcerFilesEntry4. */
extern char gOv018_PathMenuNcer;
extern char gOv018_PathWhirlNcgrJ;
extern char data_ov018_021ad398;
extern char data_ov018_021ad3e8[];
extern char gOv018_SpriteNcerFilesEntry4[];
extern char data_ov018_021ad700;
extern char gOv018_PathStartObj01Nclr;
extern char gOv018_SpriteFile7;
extern char gOv018_PathWhirlNcgrUS;
extern char gOv018_SpriteNcerFilesEntry10;
extern char gOv018_SpriteFile11;

void *gOv018_SpriteNcerFiles[12] = {
    &gOv018_PathMenuNcer,
    &gOv018_PathWhirlNcgrJ,
    &data_ov018_021ad398,
    (void *)data_ov018_021ad3e8,
    (void *)gOv018_SpriteNcerFilesEntry4,
    &data_ov018_021ad700,
    &gOv018_PathStartObj01Nclr,
    &gOv018_SpriteFile7,
    &gOv018_PathMenuNcer,
    &gOv018_PathWhirlNcgrUS,
    &gOv018_SpriteNcerFilesEntry10,
    &gOv018_SpriteFile11,
};
