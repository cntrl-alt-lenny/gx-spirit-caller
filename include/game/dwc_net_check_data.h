#ifndef GAME_DWC_NET_CHECK_DATA_H_
#define GAME_DWC_NET_CHECK_DATA_H_

/* 1 after a 302: the login request then carries the SSID */
extern int gDwcNetCheck_IsRedirected;
extern char gDwcNetCheckFreeHttpTag[16];    /* "FREE DWChttp" */
extern char gDwcNetCheckFreeBody302Tag[28];    /* "FREE DWCnetcheck->body_302" */
extern char gDwcNetCheckFreeBodyWayportLabel[32];    /* "FREE DWCnetcheck->body_wayport" */
extern char gDwcNetCheckFreeWorkTag[20];    /* "FREE DWCnetcheck" */
extern int gDwcNetCheck_AcceptsFailures;    /* 1 lets several failures count as connected */
extern char gDwcNetCheckAllocBody302Tag[28];    /* "ALLOC DWCnetcheck->body_302" */
extern char gDwcNetCheckAllocUrlTag[12];    /* "ALLOC url" */
extern char gDwcNetCheckAllocDataLenTag[16];    /* "ALLOC data_len" */
extern char gDwcNetCheckAllocWaitTag[16];    /* "ALLOC wait_len" */
extern char gDwcNetCheckAllocBodyWayportLabel[32];    /* "ALLOC DWCnetcheck->body_wayport" */
extern char gDwcNetCheckHttpResultKey[12];    /* "httpresult" */
extern char gDwcNetCheckDefaultAuthUrl[32];    /* "https://nas.nintendowifi.net/ac" */
extern char gDwcNetCheckActionKey[8];    /* "action" */
extern char gDwcNetCheckMessageValue[8];    /* "message" */
extern char gDwcNetCheckHotSpotResponseKey[16];    /* "HotSpotResponse" */
extern char gDwcNetCheckParseAction[8];    /* "parse" */
extern char gDwcNetCheckHtmlFieldName[8];    /* "HTML" */
extern char gDwcNetCheckReturnCodeKey[12];    /* "returncd" */
extern char gDwcNetCheckUrlKey[4];    /* "url" */
extern char gDwcNetCheckDataKey[8];    /* "data" */
extern char gDwcNetCheckWaitKey[8];    /* "wait" */
extern char gDwcNetCheckFreeUrlTag[12];    /* "FREE url" */
extern char gDwcNetCheckFreeDataTag[12];    /* "FREE data" */
extern char gDwcNetCheckFreeWaitTag[12];    /* "FREE wait" */
extern char gDwcNetCheckAllocTag[20];    /* "ALLOC DWCnetcheck" */
extern char gDwcNetCheckAllocHttpTag[16];    /* "ALLOC DWChttp" */

#endif /* GAME_DWC_NET_CHECK_DATA_H_ */
