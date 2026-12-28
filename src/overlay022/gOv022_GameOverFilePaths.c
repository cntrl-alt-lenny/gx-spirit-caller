/* The paths of the files in /Gameover, in the order of the FILE_ numbers in ov022_core.h. */
extern char gOv022_GameOverNclrPath[];    /* "/Gameover/game_over01.LZnclr" */
extern char gOv022_PathGameOverNanr[];    /* "/Gameover/game_over01.LZnanr" */
extern char gOv022_GameOverCellPath[];    /* "/Gameover/game_over01.LZncer" */
extern char gOv022_PathGameOverNcgr[];    /* "/Gameover/game_over01.LZncgr" */
extern char gOv022_PathGameOverUe[];    /* "/Gameover/game_over_ue.LZ5bg" */
extern char gOv022_GameOverBottomBgPath[];    /* "/Gameover/game_over_shita.LZ5bg" */

char *gOv022_GameOverFilePaths[7] = {
    gOv022_PathGameOverUe,
    gOv022_GameOverBottomBgPath,
    0,
    gOv022_PathGameOverNcgr,
    gOv022_GameOverNclrPath,
    gOv022_PathGameOverNanr,
    gOv022_GameOverCellPath,
};
