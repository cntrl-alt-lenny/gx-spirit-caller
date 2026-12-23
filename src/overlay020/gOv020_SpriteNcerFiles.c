/* The end of a table that starts at gOv020_SpriteNcgrFiles, 12 bytes before this file: the paths
 * {ncgr, nclr, nanr, ncer} of the lower sprite set (quiz), then of the upper one (quiz_ue). The
 * code reads each column through its own label, so the first entry here is the ncer of the lower
 * set and the last one the ncer of the upper set. */

extern char gOv020_PathQuizNcer;
extern char gOv020_PathQuizUeNcgr;
extern char gOv020_PathQuizUeNclr;
extern char gOv020_PathQuizUeNanr;
extern char gOv020_PathQuizUeNcer;

void *gOv020_SpriteNcerFiles[5] = {
    &gOv020_PathQuizNcer,
    &gOv020_PathQuizUeNcgr,
    &gOv020_PathQuizUeNclr,
    &gOv020_PathQuizUeNanr,
    &gOv020_PathQuizUeNcer,
};
