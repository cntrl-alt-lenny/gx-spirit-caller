#ifndef OV004_AOSS_PARAMS_H
#define OV004_AOSS_PARAMS_H

/* What the AOSS client and the settings program hand each other. */

/* The settings handed out, as the caller gets them: keys and names closed
 * with a 0. */
typedef struct {
    u8 wep64Keys[4][6];
    char wep64Name[33];
    u8 wep128Keys[4][14];
    char wep128Name[33];
    char tkipKey[64];
    char tkipName[33];
    char aesKey[64];
    char aesName[33];
} AossSettings;

/* How the caller introduces itself to the access point. */
typedef struct {
    u8 kind;
    u16 nameLength;     /* with the closing 0 */
    u8 name[0x100];
} AossUser;

/* AossParams.result */
enum {
    AOSS_RESULT_OK,
    AOSS_RESULT_NOT_FOUND,
    AOSS_RESULT_SEVERAL_FOUND,
    AOSS_RESULT_NO_ANSWER_1,    /* to the first request */
    AOSS_RESULT_NO_ANSWER_2,
    AOSS_RESULT_NO_ANSWER_3,
    AOSS_RESULT_NOT_STORED,     /* the settings received are not valid text */
    AOSS_RESULT_REFUSED_2,      /* the access point sent the error -2 */
    AOSS_RESULT_REFUSED_3,      /* -3 */
    AOSS_RESULT_FAILED = 15
};

/* What the caller asks for, and the result. */
typedef struct AossParams {
    u16 security;       /* wanted ciphers, then the ones received */
    AossUser user;
    s16 scanCount;      /* -1 in these five: the default */
    s16 scanInterval;
    s16 retryCount;
    s16 retryInterval;
    s16 timeout;
    u8 mac[6];
    u8 result;          /* AOSS_RESULT_... */
    AossSettings settings;
} AossParams;

#endif
