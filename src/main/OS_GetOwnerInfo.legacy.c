#include <nitro/mi.h>

/* The console's settings in shared memory, as far as this file reads them. */
typedef struct {
    unsigned char pad00[2];
    unsigned char unk02_0 : 4;
    unsigned char : 4;
    unsigned char birthMonth;     /* 0x03 (guess: which of the two is the month) */
    unsigned char birthDay;       /* 0x04 */
    unsigned char pad05;
    unsigned short nickname[10];  /* 0x06 */
    unsigned char nicknameLength; /* 0x1a */
    unsigned char pad1b;
    unsigned short comment[26];   /* 0x1c (guess) */
    unsigned char commentLength;  /* 0x50 */
    unsigned char pad51[0x13];
    unsigned short language : 3;  /* 0x64 */
    unsigned short : 13;
} ConsoleSettings;

#define CONSOLE_SETTINGS ((ConsoleSettings *)0x027ffc80)

typedef struct OwnerInfo {
    unsigned char language;
    unsigned char unk01;
    unsigned char birthMonth;
    unsigned char birthDay;
    unsigned short nickname[10];   /* 0x04 */
    unsigned short nicknameLength; /* 0x18 */
    unsigned short comment[26];    /* 0x1a */
    unsigned short commentLength;  /* 0x4e */
} OwnerInfo;                       /* 0x50 bytes */

/* Both text buffers are copied in full, with their lengths stored separately. */
void OS_GetOwnerInfo(OwnerInfo *out) {
    ConsoleSettings *settings = CONSOLE_SETTINGS;

    out->language = settings->language;
    out->unk01 = settings->unk02_0;
    out->birthMonth = settings->birthMonth;
    out->birthDay = settings->birthDay;
    out->nicknameLength = settings->nicknameLength;
    out->commentLength = settings->commentLength;
    MIi_CpuCopy16(settings->nickname, out->nickname, sizeof(out->nickname));
    MIi_CpuCopy16(settings->comment, out->comment, sizeof(out->comment));
}
