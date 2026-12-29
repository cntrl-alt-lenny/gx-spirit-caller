#include "../game/buddy_service.h"
#include "../game/cps.h"
#include "../game/thread_ops.h"
#include "../game/data_strings.h"

/* Runtime_GetStringLength  the length of a text */

/* The connection check, on its own thread:
 * 1. GET the connection test page: it answers 200, or a hot spot redirects with 302.
 * 2. With no user id yet, log in; the request asks for an account ("acctcreate"). After a 200 the
 *    console is then connected.
 * 3. After a 302, send the saved reply, status and headers included, to the login server as "HTML"
 *    with "action=parse".
 * 4. The server answers with a url, data and maybe a wait time: POST data to url, keep the answer,
 *    wait, and start again. If the test is still redirected, send that answer with "action=message"
 *    and stop. */
#include <nitro/os_sync.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

#define MAX_WAIT_MS 180000

extern int gDwcNetCheck_AcceptsFailures; /* 1 lets several failures count as connected */
extern int gDwcNetCheck_IsRedirected; /* 1 after a 302: the login request then carries the SSID */
extern int gErrno; /* 0x22 after atol when the number does not fit */
extern DwcHttpParams gDwcNetCheckHttpParam;
extern DwcAuthConfig gDwcNetCheckAuthConfig;

extern char gDwcNetCheckAllocBody302Tag[]; /* "ALLOC DWCnetcheck->body_302" */
extern char gDwcNetCheckFreeBody302Tag[]; /* "FREE DWCnetcheck->body_302" */
extern char gDwcNetCheckAllocUrlTag[]; /* "ALLOC url" */
extern char gDwcNetCheckAllocDataLenTag[]; /* "ALLOC data_len" */
extern char gDwcNetCheckAllocWaitTag[]; /* "ALLOC wait_len" */
extern char gDwcNetCheckAllocBodyWayportLabel[]; /* "ALLOC DWCnetcheck->body_wayport" */
extern char gDwcNetCheckHttpResultKey[]; /* "httpresult" */
extern char gDwcNetCheckDefaultAuthUrl[]; /* "https://nas.nintendowifi.net/ac" */
extern char gDwcNetCheckActionKey[]; /* "action" */
extern char gDwcNetCheckMessageValue[]; /* "message" */
extern char gDwcNetCheckHotSpotResponseKey[]; /* "HotSpotResponse" */
extern char gDwcNetCheckFreeBodyWayportLabel[]; /* "FREE DWCnetcheck->body_wayport" */
extern char gDwcNetCheckParseAction[]; /* "parse" */
extern char gDwcNetCheckHtmlFieldName[]; /* "HTML" */
extern char gDwcNetCheckReturnCodeKey[]; /* "returncd" */
extern char gDwcNetCheckUrlKey[]; /* "url" */
extern char gDwcNetCheckDataKey[]; /* "data" */
extern char gDwcNetCheckWaitKey[]; /* "wait" */
extern char gDwcNetCheckFreeUrlTag[]; /* "FREE url" */
extern char gDwcNetCheckFreeDataTag[]; /* "FREE data" */
extern char gDwcNetCheckFreeWaitTag[]; /* "FREE wait" */

/* Ends the thread with a status; CLOSE first releases what the request holds
 * (DwcHttp_CleanupRequest). */
#define CLOSE(n)                                  \
    {                                             \
        DwcHttp_CleanupRequest(gDwcNetCheckHttp);    \
        DwcNetCheck_SetStatus(n);                 \
        goto freeFields;                          \
    }
#define STATUS(n)                 \
    {                             \
        DwcNetCheck_SetStatus(n); \
        goto freeFields;          \
    }

void DwcNetCheck_RunWorker(void) {
    char *url = 0;
    int httpStatus;
    DwcHttpAllocFunc allocFunc = gDwcNetCheckWork->config.alloc;
    DwcHttpFreeFunc freeFunc = gDwcNetCheckWork->config.free;
    char *body = 0;
    char *response;
    int urlSize;
    int bodySize;
    char *waitText = 0;
    int waitSize;
    int returnCode;
    int decodedSize;
    int waitSeconds;
    int waitMs;
    char *copy;
    char returnCodeText[4];
    DwcWifiInfo wifiInfo;
    DwcAuthResult authResult;
    DwcAuthDeviceFields fields;

    for (;;) {
        gDwcNetCheckHttpParam.method = DWC_HTTP_GET;
        gDwcNetCheckHttpParam.recvSize = 0x1000;
        gDwcNetCheckHttpParam.alloc = allocFunc;
        gDwcNetCheckHttpParam.timeout = 20000;
        gDwcNetCheckHttpParam.free = freeFunc;
        gDwcNetCheckHttpParam.url = gDwcNetCheckUrl;
        gDwcNetCheckWork->errorCode = -2;
        if (DwcHttp_InitRequest(gDwcNetCheckHttp, &gDwcNetCheckHttpParam)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        if (DwcHttp_FinishHeaders(gDwcNetCheckHttp)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        DwcHttp_StartRequestThread(gDwcNetCheckHttp,
                                   OS_GetThreadPriority(gOsThreadInfo.current) - 1);
        if (gDwcNetCheckHttp->thread.id) {
            OS_JoinThread(&gDwcNetCheckHttp->thread);
        }
        switch (gDwcNetCheckHttp->result) {
        case DWC_HTTP_ERROR_RESOLVE:
            gDwcNetCheckWork->errorCode = -1;
        default:
            CLOSE(DWC_NETCHECK_ERROR_CONNECT)
        case DWC_HTTP_DONE:
            break;
        }
        if (DwcHttp_ParseResponse(gDwcNetCheckHttp, 0) != 1) {
            CLOSE(DWC_NETCHECK_ERROR_REPLY)
        }
        httpStatus = atol(DwcHttp_FindField(gDwcNetCheckHttp, gDwcNetCheckHttpResultKey));
        if (gErrno == 0x22) {
            STATUS(DWC_NETCHECK_ERROR_REPLY)
        }
        if (httpStatus != 200) {
            if (httpStatus == 302) {
                gDwcNetCheck_IsRedirected = 1;
                if (gDwcNetCheckWork->bodyWayport) {
                    gDwcNetCheckWork->errorCode = -6;
                    DwcHttp_CleanupRequest(gDwcNetCheckHttp);
                    gDwcNetCheckHttpParam.url = gDwcAuth_HttpParams.url;
                    gDwcNetCheckHttpParam.method = DWC_HTTP_POST;
                    gDwcNetCheckHttpParam.recvSize = 0x200;
                    gDwcNetCheckHttpParam.alloc = allocFunc;
                    gDwcNetCheckHttpParam.free = freeFunc;
                    gDwcNetCheckHttpParam.timeout = 20000;
                    if (strcmp((u8 *)gDwcAuth_HttpParams.url, (u8 *)gDwcNetCheckDefaultAuthUrl)) {
                        gDwcNetCheckHttpParam.otherServer = 1;
                    }
                    if (DwcHttp_InitRequest(gDwcNetCheckHttp, &gDwcNetCheckHttpParam)) {
                        CLOSE(DWC_NETCHECK_ERROR_REQUEST)
                    }
                    if (!DwcAuth_LoadDeviceFields(&fields) ||
                        !DwcAuth_AppendRequestFields(gDwcNetCheckHttp, &fields, 1)) {
                        CLOSE(DWC_NETCHECK_ERROR_FIELD)
                    }
                    if (DwcHttp_AppendFormField(gDwcNetCheckHttp, gDwcNetCheckActionKey, gDwcNetCheckMessageValue, 7) ||
                        ((response = gDwcNetCheckWork->bodyWayport),
                         DwcHttp_AppendFormField(gDwcNetCheckHttp, gDwcNetCheckHotSpotResponseKey, response,
                                                 Runtime_GetStringLength(response)))) {
                        CLOSE(DWC_NETCHECK_ERROR_FIELD)
                    }
                    freeFunc(gDwcNetCheckFreeBodyWayportLabel, gDwcNetCheckWork->bodyWayport, 0);
                    gDwcNetCheckWork->bodyWayport = 0;
                    if (DwcHttp_FinishHeaders(gDwcNetCheckHttp)) {
                        CLOSE(DWC_NETCHECK_ERROR_REQUEST)
                    }
                    DwcHttp_StartRequestThread(gDwcNetCheckHttp,
                                               OS_GetThreadPriority(gOsThreadInfo.current) - 1);
                    if (gDwcNetCheckHttp->thread.id) {
                        OS_JoinThread(&gDwcNetCheckHttp->thread);
                    }
                    switch (gDwcNetCheckHttp->result) {
                    case DWC_HTTP_ERROR_RESOLVE:
                        gDwcNetCheckWork->errorCode = -1;
                    default:
                        CLOSE(DWC_NETCHECK_ERROR_CONNECT)
                    case DWC_HTTP_DONE:
                        break;
                    }
                    CLOSE(DWC_NETCHECK_HOTSPOT_ANSWERED)
                }
                response = gDwcNetCheckHttp->reply.buffer;
                if (!response) {
                    CLOSE(DWC_NETCHECK_ERROR_REPLY)
                }
                gDwcNetCheckWork->body302 = allocFunc(gDwcNetCheckAllocBody302Tag, Runtime_GetStringLength(response) + 1);
                copy = gDwcNetCheckWork->body302;
                if (!copy) {
                    CLOSE(DWC_NETCHECK_ERROR_MEMORY)
                }
                strncpy(copy, response, Runtime_GetStringLength(response));
            } else {
                CLOSE(DWC_NETCHECK_ERROR_HTTP_STATUS)
            }
        }
        DwcHttp_CleanupRequest(gDwcNetCheckHttp);
        DWCi_BM_GetWiFiInfo(&wifiInfo);
        if (wifiInfo.userId == 0) {
            gDwcNetCheckWork->errorCode = -3;
            gDwcNetCheckAuthConfig.ingamesn[0] = 0;
            gDwcNetCheckAuthConfig.gsbrcd[0] = 0;
            gDwcNetCheckAuthConfig.alloc = gDwcNetCheckWork->config.alloc;
            gDwcNetCheckAuthConfig.free = gDwcNetCheckWork->config.free;
            if (DwcAuth_StartRequest(&gDwcNetCheckAuthConfig, gDwcNetCheckHttp)) {
                STATUS(DWC_NETCHECK_ERROR_AUTH_START)
            }
            DwcAuth_WaitForWorker();
            if (DwcAuth_GetStatus() != DWC_AUTH_DONE) {
                if (DwcAuth_GetStatus() == DWC_AUTH_ERROR_RESOLVE) {
                    gDwcNetCheckWork->errorCode = -1;
                } else {
                    DwcAuth_CopyResult(&authResult);
                    /* -23302: the login server answered with HTTP status 302. */
                    if (gDwcNetCheck_AcceptsFailures == 1 &&
                        (authResult.code == -23302 ||
                         DwcAuth_GetStatus() == DWC_AUTH_ERROR_CONNECT)) {
                        gDwcNetCheckWork->errorCode = 0;
                        DwcAuth_FreeResources();
                        STATUS(DWC_NETCHECK_CONNECTED)
                    }
                    gDwcNetCheckWork->errorCode = authResult.code;
                }
                DwcAuth_FreeResources();
                STATUS(DWC_NETCHECK_ERROR_AUTH)
            }
            DwcAuth_FreeResources();
        }
        if (httpStatus == 200) {
            gDwcNetCheckWork->errorCode = 0;
            STATUS(DWC_NETCHECK_CONNECTED)
        }
        gDwcNetCheckWork->errorCode = -4;
        gDwcNetCheckHttpParam.alloc = allocFunc;
        gDwcNetCheckHttpParam.method = DWC_HTTP_POST;
        gDwcNetCheckHttpParam.free = freeFunc;
        gDwcNetCheckHttpParam.recvSize = 0x1000;
        gDwcNetCheckHttpParam.timeout = 40000;
        gDwcNetCheckHttpParam.url = gDwcAuth_HttpParams.url;
        if (strcmp((u8 *)gDwcAuth_HttpParams.url, (u8 *)gDwcNetCheckDefaultAuthUrl)) {
            gDwcNetCheckHttpParam.otherServer = 1;
        }
        if (DwcHttp_InitRequest(gDwcNetCheckHttp, &gDwcNetCheckHttpParam)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        if (!DwcAuth_LoadDeviceFields(&fields) ||
            !DwcAuth_AppendRequestFields(gDwcNetCheckHttp, &fields, 1)) {
            CLOSE(DWC_NETCHECK_ERROR_FIELD)
        }
        if (DwcHttp_AppendFormField(gDwcNetCheckHttp, gDwcNetCheckActionKey, gDwcNetCheckParseAction, 5) ||
            ((response = gDwcNetCheckWork->body302),
             DwcHttp_AppendFormField(gDwcNetCheckHttp, gDwcNetCheckHtmlFieldName, response, Runtime_GetStringLength(response)))) {
            CLOSE(DWC_NETCHECK_ERROR_FIELD)
        }
        freeFunc(gDwcNetCheckFreeBody302Tag, gDwcNetCheckWork->body302, 0);
        gDwcNetCheckWork->body302 = 0;
        if (DwcHttp_FinishHeaders(gDwcNetCheckHttp)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        DwcHttp_StartRequestThread(gDwcNetCheckHttp,
                                   OS_GetThreadPriority(gOsThreadInfo.current) - 1);
        if (gDwcNetCheckHttp->thread.id) {
            OS_JoinThread(&gDwcNetCheckHttp->thread);
        }
        switch (gDwcNetCheckHttp->result) {
        case DWC_HTTP_ERROR_CONNECT:
            DwcHttp_CleanupRequest(gDwcNetCheckHttp);
            if (gDwcNetCheck_AcceptsFailures == 1) {
                gDwcNetCheckWork->errorCode = 0;
                STATUS(DWC_NETCHECK_CONNECTED)
            }
            STATUS(DWC_NETCHECK_ERROR_CONNECT)
        case DWC_HTTP_ERROR_RESOLVE:
            gDwcNetCheckWork->errorCode = -1;
        default:
            CLOSE(DWC_NETCHECK_ERROR_CONNECT)
        case DWC_HTTP_DONE:
            break;
        }
        if (DwcHttp_ParseResponse(gDwcNetCheckHttp, 0) != 1) {
            CLOSE(DWC_NETCHECK_ERROR_REPLY)
        }
        httpStatus = atol(DwcHttp_FindField(gDwcNetCheckHttp, gDwcNetCheckHttpResultKey));
        if (gErrno == 0x22) {
            CLOSE(DWC_NETCHECK_ERROR_REPLY)
        }
        if (httpStatus != 200) {
            DwcHttp_CleanupRequest(gDwcNetCheckHttp);
            if (gDwcNetCheck_AcceptsFailures == 1 && httpStatus == 302) {
                gDwcNetCheckWork->errorCode = 0;
                STATUS(DWC_NETCHECK_CONNECTED)
            }
            STATUS(DWC_NETCHECK_ERROR_REPLY)
        }
        if (DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckReturnCodeKey,
                                returnCodeText, sizeof(returnCodeText)) <= 0) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        returnCode = atol(returnCodeText);
        if (gErrno == 0x22) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        if (gDwcNetCheck_AcceptsFailures == 1 && returnCode == 114) {
            gDwcNetCheckWork->errorCode = 0;
            STATUS(DWC_NETCHECK_CONNECTED)
        }
        if (returnCode >= 100) {
            CLOSE(DWC_NETCHECK_ERROR_AUTH)
        }
        urlSize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckUrlKey, 0, 0);
        if (urlSize <= 0) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        bodySize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckDataKey, 0, 0);
        if (bodySize <= 0) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        waitSize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckWaitKey, 0, 0);
        url = allocFunc(gDwcNetCheckAllocUrlTag, urlSize + 1);
        if (!url) {
            CLOSE(DWC_NETCHECK_ERROR_MEMORY)
        }
        body = allocFunc(gDwcNetCheckAllocDataLenTag, bodySize + 1);
        if (!body) {
            CLOSE(DWC_NETCHECK_ERROR_MEMORY)
        }
        if (waitSize > 0) {
            waitText = allocFunc(gDwcNetCheckAllocWaitTag, waitSize + 1);
            if (!waitText) {
                CLOSE(DWC_NETCHECK_ERROR_MEMORY)
            }
        }
        decodedSize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckUrlKey, url, urlSize + 1);
        if (decodedSize < 0) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        url[decodedSize] = 0;
        decodedSize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckDataKey, body, bodySize + 1);
        if (decodedSize < 0) {
            CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
        }
        body[decodedSize] = 0;
        waitMs = 0;
        if (waitSize > 0) {
            decodedSize = DwcHttp_DecodeField(gDwcNetCheckHttp, gDwcNetCheckWaitKey, waitText, waitSize + 1);
            if (decodedSize < 0) {
                CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
            }
            waitText[decodedSize] = 0;
            waitSeconds = atol(waitText);
            if (gErrno == 0x22) {
                CLOSE(DWC_NETCHECK_ERROR_PARSE_REPLY)
            }
            /* The reply counts in seconds. */
            waitMs = waitSeconds * 1000;
            if (waitMs > MAX_WAIT_MS) {
                waitMs = MAX_WAIT_MS;
            }
        }
        DwcHttp_CleanupRequest(gDwcNetCheckHttp);
        gDwcNetCheckWork->errorCode = -5;
        gDwcNetCheckHttpParam.alloc = allocFunc;
        gDwcNetCheckHttpParam.url = url;
        gDwcNetCheckHttpParam.free = freeFunc;
        gDwcNetCheckHttpParam.method = DWC_HTTP_POST;
        gDwcNetCheckHttpParam.recvSize = 0x1000;
        gDwcNetCheckHttpParam.timeout = 120000;
        if (DwcHttp_InitRequest(gDwcNetCheckHttp, &gDwcNetCheckHttpParam)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        if (DwcHttp_AppendRequestText(gDwcNetCheckHttp, body)) {
            CLOSE(DWC_NETCHECK_ERROR_FIELD)
        }
        if (DwcHttp_FinishHeaders(gDwcNetCheckHttp)) {
            CLOSE(DWC_NETCHECK_ERROR_REQUEST)
        }
        DwcHttp_StartRequestThread(gDwcNetCheckHttp,
                                   OS_GetThreadPriority(gOsThreadInfo.current) - 1);
        if (gDwcNetCheckHttp->thread.id) {
            OS_JoinThread(&gDwcNetCheckHttp->thread);
        }
        switch (gDwcNetCheckHttp->result) {
        case DWC_HTTP_ERROR_RESOLVE:
            gDwcNetCheckWork->errorCode = -1;
        default:
            CLOSE(DWC_NETCHECK_ERROR_CONNECT)
        case DWC_HTTP_DONE:
            break;
        }
        if (DwcHttp_ParseResponse(gDwcNetCheckHttp, 1) != 1) {
            CLOSE(DWC_NETCHECK_ERROR_REPLY)
        }
        response = gDwcNetCheckHttp->reply.buffer;
        if (!response) {
            CLOSE(DWC_NETCHECK_ERROR_REPLY)
        }
        gDwcNetCheckWork->bodyWayport = allocFunc(gDwcNetCheckAllocBodyWayportLabel, Runtime_GetStringLength(response) + 1);
        copy = gDwcNetCheckWork->bodyWayport;
        if (!copy) {
            CLOSE(DWC_NETCHECK_ERROR_MEMORY)
        }
        strncpy(copy, response, Runtime_GetStringLength(response));
        DwcHttp_CleanupRequest(gDwcNetCheckHttp);
        OS_Sleep(waitMs);
    }
freeFields:
    if (url) {
        freeFunc(gDwcNetCheckFreeUrlTag, url, 0);
    }
    if (body) {
        freeFunc(gDwcNetCheckFreeDataTag, body, 0);
    }
    if (waitText) {
        freeFunc(gDwcNetCheckFreeWaitTag, waitText, 0);
    }
}
