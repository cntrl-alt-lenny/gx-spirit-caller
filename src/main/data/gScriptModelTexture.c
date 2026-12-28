typedef struct {
    unsigned char byte0;
    char _pad1[3];
    unsigned short half4;
    unsigned short half6;
    char _pad7[0x1c - 0x8];
    int word1c;
} Overlay0219a8f4;

Overlay0219a8f4 gScriptModelTexture;
