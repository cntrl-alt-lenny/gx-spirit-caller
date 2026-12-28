#ifndef GAME_SCAN_FORMAT_DATA_H_
#define GAME_SCAN_FORMAT_DATA_H_

typedef struct {
    unsigned char suppress, width_set, length, conversion;
    int width;
    unsigned char set[32];
} ScanFormat;
extern const ScanFormat gDefaultScanFormat;

#endif
