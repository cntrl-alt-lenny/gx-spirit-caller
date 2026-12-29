#ifndef GAME_DWC_HTTP_DATA_H_
#define GAME_DWC_HTTP_DATA_H_

extern char gDwcHttpAllocLabelTag[32];    /* "ALLOC result->entry[i].label" */
extern char gDwcHttp_AllocValueTag[32];    /* "ALLOC result->entry[i].value" */
extern char gDwcHttpFreeEntryLabelTag[28];    /* "FREE result->entry[i].label" */
extern char gDwcHttp_FreeValueTag[28];    /* "FREE result->entry[i].value" */
extern char gDwcHttpAllocBufferTag[20];    /* "ALLOC buf->buffer" */
extern char gDwcHttpFirstFieldFormat[4];    /* "%s=" */
extern char gDwcHttpNextFieldFormat[8];    /* "&%s=" */
extern char gDwcHttpTextFormat[4];
extern char gDwcHttp_FreeBufferTag[20];    /* "FREE buf->buffer" */
extern char gDwcHttp_FreeLowRecvBufTag[24];    /* "FREE http->lowrecvbuf" */
extern char gDwcHttpFreeLowSendBufTag[24];    /* "FREE http->lowsendbuf" */
extern char gDwcHttpConnectionHeader[12];    /* "Connection" */
extern char gDwcHttpConnectionCloseValue[8];    /* "close" */
extern char gDwcHttpContentLengthFormat[4];    /* "%d" */
extern char gDwcHttpContentLengthName[16];    /* "Content-Length" */
extern char gDwcHttpFreeResponseLabelTag[28];    /* "FREE array_entry[i].label" */
extern char gDwcHttpFreeEntryValueTag[28];    /* "FREE array_entry[i].value" */
extern char gDwcHttpAllocNewBufferTag[16];    /* "ALLOC newptr" */
extern char gDwcHttpAllocLowRecvBufTag[24];    /* "ALLOC http->lowrecvbuf" */
extern char gDwcHttpAllocLowSendBufTag[24];    /* "ALLOC http->lowsendbuf" */
extern char gDwcHttpContentLengthHeader[20];
extern char gDwcHttpResultKey[12];    /* "httpresult" */
/* A copy of params.otherServer; no code of the main program seen here reads it. */
extern int gDwcHttpUsesOtherServer;

#endif /* GAME_DWC_HTTP_DATA_H_ */
