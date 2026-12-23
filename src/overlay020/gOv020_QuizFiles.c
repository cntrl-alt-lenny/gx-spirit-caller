/* Cluster D-1 wave 2 — gOv020_QuizFiles (32 bytes = 8 pointers). */

extern char gOv020_PathIndx;
extern char gOv020_PathExam;
extern char gOv020_PathTrue0;
extern char gOv020_PathTrue1;
extern char gOv020_PathFalse0;
extern char gOv020_PathFalse1;
extern char gOv020_PathFalse2;
extern char gOv020_PathFalse3;

void *gOv020_QuizFiles[8] = {
    &gOv020_PathIndx,
    &gOv020_PathExam,
    &gOv020_PathTrue0,
    &gOv020_PathTrue1,
    &gOv020_PathFalse0,
    &gOv020_PathFalse1,
    &gOv020_PathFalse2,
    &gOv020_PathFalse3,
};
