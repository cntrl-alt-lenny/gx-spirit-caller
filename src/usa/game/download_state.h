#ifndef GAME_DOWNLOAD_STATE_H_
#define GAME_DOWNLOAD_STATE_H_

/* second argument of WMi_StartParentEx */
extern int gMbStartParentOption;    /* 1 from Mb_InitWork */
extern unsigned short *gMbInitListCursor;    /* a list that ends with 0 */
extern unsigned char gMbNextGameInfoId;    /* the next MbGameInfo.id */
extern unsigned char gMbGameInfoBeacon_FragmentData[];
extern unsigned short gMbMultibootText[];

#endif /* GAME_DOWNLOAD_STATE_H_ */
