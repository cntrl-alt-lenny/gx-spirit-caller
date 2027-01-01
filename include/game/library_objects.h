/* game/library_objects.h: objects of the Wi-Fi, list and heap, 2D, 3D and sound libraries in main.
 *
 * From our own matched code. Plain C types only, because our files define u32 in two ways.
 * Members marked (guess) are not proven; `unk` and `pad` are unknown or unread. */
#ifndef GAME_LIBRARY_OBJECTS_H_
#define GAME_LIBRARY_OBJECTS_H_

#include "game/joint_scale_cache.h"
#include <nitro/vec.h>
#include <nitro/fs.h>

/* ---- Lists and heaps ---------------------------------------------------------------------- */

typedef struct {
    void *prev;
    void *next;
} FndLink;

typedef struct FndList {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset; /* where each object holds its FndLink */
} FndList;                     /* 0xc bytes */

extern FndList gRootHeapList;
extern FndList gSndFreeSeqPlayers;
extern FndList gSndSeqPlayerPriorityList;
extern FndList gSndStrmList;

typedef struct {
    int buffer;
    int volumeOffset;
} SndStreamChannel;

extern SndStreamChannel gNNS_SndStrmChannels[16];

#define FND_LINK(list, object) ((FndLink *)((char *)(object) + (list)->linkOffset))

/* The start of every heap. */
typedef struct FndHeapHead {
    unsigned int signature; /* 'EXPH', 'FRMH' */
    FndLink link;
    FndList children;
    void *start;            /* 0x18: of the memory the heap hands out */
    void *end;              /* 0x1c */
    union {
        unsigned int flags; /* 0x20 */
        volatile unsigned int optionWord;
        struct { volatile unsigned int option : 8; unsigned int : 24; };
    };
} FndHeapHead;              /* 0x24 bytes */

#define FND_EXPHEAP_SIGNATURE 0x45585048u /* 'EXPH' */
#define FND_FRMHEAP_SIGNATURE 0x46524d48u /* 'FRMH' */
#define FND_MBLOCK_FREE 0x4652            /* 'FR' */
#define FND_MBLOCK_USED 0x5544            /* 'UD' */

/* The header in front of each block of an exp heap. */
typedef struct FndMBlock {
    unsigned short signature;
    unsigned short attribute;
    unsigned int size; /* of the memory after this header */
    struct FndMBlock *prev;
    struct FndMBlock *next;
} FndMBlock;           /* 0x10 bytes */

typedef struct FndMBlockList {
    FndMBlock *head;
    FndMBlock *tail;
} FndMBlockList;

/* Follows the FndHeapHead of an exp heap. */
typedef struct {
    FndMBlockList freeList;   /* 0x00 */
    FndMBlockList usedList;   /* 0x08 */
    unsigned short groupId;   /* 0x10 (guess) */
    unsigned short allocMode; /* 0x12: bit 0 is cleared at the start (guess) */
} FndExpHeapBody;             /* 0x14 bytes */

/* Follows the FndHeapHead of a frame heap, which hands out memory from both ends. */
typedef struct {
    void *headAlloc; /* 0x00: where the next block from the start goes */
    void *tailAlloc; /* 0x04: where the blocks from the end begin */
    void *states;    /* 0x08: saved states, NULL when there are none (guess) */
} FndFrmHeapBody;

/* ---- Sound heap --------------------------------------------------------------------------- */

typedef struct SndHeapSection {
    FndList blocks;
    FndLink link; /* 0x0c: in SndHeap.sectionList */
} SndHeapSection;

typedef struct SndHeap {
    void *frameHeap;
    FndList sectionList; /* list of SndHeapSection */
} SndHeap;               /* 0x10 bytes */

typedef void (*SndHeapDisposeCallback)(void *memory, int size, int arg1, int arg2);

typedef struct {
    FndLink link;
    int size;                       /* 0x08: as asked for */
    SndHeapDisposeCallback dispose; /* 0x0c */
    int arg1, arg2;                 /* 0x10: for dispose */
    int pad18[2];
} SndHeapBlock; /* 0x20 bytes, the memory follows */

/* ---- Wi-Fi connection manager ------------------------------------------------------------- */

/* One access point that a scan found. */
typedef struct WcmApEntry {
    unsigned char used;
    unsigned char pad01;
    unsigned short scanValue;  /* 0x02: the scan's second value for it */
    unsigned int index;        /* 0x04: its number in the list */
    struct WcmApEntry *prev;   /* 0x08 */
    struct WcmApEntry *next;   /* 0x0c */
    unsigned char bssDesc[0xc0]; /* 0x10: from the scan; the BSSID is at +4 */
} WcmApEntry;                  /* 0xd0 bytes */

/* At the start of the buffer for the list; the entries follow. */
typedef struct {
    unsigned int count;
    WcmApEntry *head;
    WcmApEntry *tail;
} WcmApList; /* 0xc bytes */

/* What WM_StartScanEx is given. */
typedef struct WcmScanParam {
    void *scanBuffer;
    unsigned short scanBufferSize;
    unsigned short channelList;
    unsigned short maxChannelTime;
    unsigned char bssid[6];
    unsigned short scanType;
    unsigned short ssidLength;
    unsigned char ssid[0x20];
    unsigned short unk34;
} WcmScanParam;

#define WCM_BSS_DESC_SIZE 0xc0
#define WCM_WORK_MIN_SIZE 0x2300
#define WCM_PHASE_INITIALIZED 1 /* what WCM_Init leaves and WCM_Finish asks for */
#define WCM_PHASE_CONNECTED 9   /* data can be sent */
#define WCM_PHASE_STARTING 2
#define WCM_PHASE_IDLE 3        /* started; a search or a connection can begin */
#define WCM_PHASE_CLEANING_UP 4
#define WCM_PHASE_SEARCH_STARTING 5
#define WCM_PHASE_SEARCHING 6
#define WCM_PHASE_SEARCH_ENDING 7
#define WCM_PHASE_CONNECTING 8
#define WCM_PHASE_DISCONNECTING 10
#define WCM_PHASE_FATAL 11      /* WcmSetPhase never leaves it */
#define WCM_PHASE_ERROR 12      /* WCM_TerminateAsync, or a finished WM_Reset, leaves it */
#define WCM_PHASE_TERMINATING 13

/* What the WCM functions return. Notices use OK, FAILED and FATAL. */
enum {
    WCM_RESULT_OK = 0,          /* done, or already so */
    WCM_RESULT_FAILED = 1,      /* wrong phase or parameter, or a radio error */
    WCM_RESULT_IN_PROGRESS = 2, /* the same request is running */
    WCM_RESULT_STARTED = 3,     /* a notice will tell the end */
    WCM_RESULT_FIFO_ERROR = 4,  /* WM_ERRCODE_FIFO_ERROR: nothing was started */
    WCM_RESULT_NO_WIRELESS = 5, /* WM is disabled, or has no channel it may use */
    WCM_RESULT_SMALL_BUFFER = 6,
    WCM_RESULT_FATAL = 7
};

/* WcmWork.notifyId and the first number of a notice. */
enum {
    WCM_NOTICE_NONE = 0,
    WCM_NOTICE_STARTUP = 1,
    WCM_NOTICE_CLEANUP = 2,
    WCM_NOTICE_BEGIN_SEARCH = 3,
    WCM_NOTICE_END_SEARCH = 4,
    WCM_NOTICE_CONNECT = 5,
    WCM_NOTICE_DISCONNECT = 6,
    WCM_NOTICE_FOUND = 7,       /* an access point was found, or the running search failed */
    WCM_NOTICE_SCAN_ROUND = 8,  /* every wanted channel was scanned once more */
    WCM_NOTICE_TERMINATE = 9
};

/* WcmWork.option. Each part has a bit that makes WCM_UpdateOption replace it. */
#define WCM_OPTION_CHANNELS 0x3ffe          /* bit n: scan channel n */
#define WCM_OPTION_SET_CHANNELS 0x8000
#define WCM_OPTION_UNK10000 0x10000         /* clears WM_StartConnectEx's fourth argument */
#define WCM_OPTION_SET_UNK10000 0x20000
#define WCM_OPTION_UNK40000 0x40000         /* sets WM_StartConnectEx's last argument */
#define WCM_OPTION_SET_UNK40000 0x80000
#define WCM_OPTION_UNK100000 0x100000       /* scanType 0 instead of 1 */
#define WCM_OPTION_SET_UNK100000 0x200000
#define WCM_OPTION_SCAN_ROUNDS 0x400000     /* sends WCM_NOTICE_SCAN_ROUND */
#define WCM_OPTION_SET_SCAN_ROUNDS 0x800000
#define WCM_OPTION_DEFAULT 0xaaa082         /* channels 1, 7 and 13; every other part is 0 */

#include "wcm_records.h"

/* The keep-alive alarm: 70 seconds in ticks of OS_GetTick. */
#define WCM_KEEP_ALIVE_TICKS (70000ULL * 33514 / 64)

/* The work area that WCM_Init is given. */
typedef struct {
    unsigned char wmWork[0xf00];      /* 0x0000: for WM_Init */
    unsigned char sendBuffer[0x600];  /* 0x0f00 */
    unsigned char recvBuffer[0x620];  /* 0x1500: DCF data; scan results while searching */
    unsigned char pad1b20[0x620];
    union {
        unsigned char bssDesc[0xc0];  /* 0x2140: the access point to join; BSSID at +4 */
        WcmBssDesc bss;               /* the same */
    };
    unsigned char wepKey[0x50];       /* 0x2200 */
    unsigned char wepMode;            /* 0x2250 */
    unsigned char wepKeyId;           /* 0x2251 (guess) */
    unsigned char pad2252[0xe];
    int phase;                        /* 0x2260 */
    unsigned int option;              /* 0x2264 */
    unsigned short scanPeriod;        /* 0x2268: 0 takes WM's own */
    unsigned char apListLocked;       /* 0x226a: nonzero: scans add nothing */
    unsigned char resetting;          /* 0x226b: WM_Reset was started */
    unsigned int dmaNo;               /* 0x226c: WM_Init's second argument (guess) */
    WcmApList *apList;                /* 0x2270 */
    unsigned int apListSize;          /* 0x2274: bytes */
    unsigned int apListMode;          /* 0x2278: 1: a full list reuses its first entry */
    void (*notify)(void *event);      /* 0x227c */
    unsigned short notifyId;          /* 0x2280: the request the next notice answers (guess) */
    unsigned short aid;               /* 0x2282: number given by the access point (guess) */
    unsigned int scanCount;           /* 0x2284 */
    WcmScanParam scanParam;           /* 0x2288 */
    unsigned char pad22c0[0xc];
    unsigned char keepAliveAlarm[0x2c]; /* 0x22cc */
    unsigned short connectResult;       /* 0x22f8 (guess) */
    unsigned char pad22fa[6];
} WcmWork;

/* The state of the network interface on top of WCM. One view of three data that follow each other:
 * gWcmCpsifWork, gWCM_SendDcfThreadQueue and gWcmCpsifMutex (from mutex on). */
typedef struct {
    unsigned char initialized;
    unsigned char pad01[3];
    void *sendQueueHead;       /* 0x04: the threads that wait for a send to end */
    void *sendQueueTail;       /* 0x08 */
    unsigned char mutex[0x18]; /* 0x0c: an OSMutex */
    int sendResult;            /* 0x24: 0 is success */
    void (*recvCallback)(void *, void *, unsigned char *, unsigned int); /* 0x28 */
} WcmCpsifWork;

/* ---- 2D ----------------------------------------------------------------------------------- */

#include "animation_data.h"

#define G2D_SRT_ENABLED 1
#define G2D_SRT_SCALE 2
#define G2D_SRT_ROTZ 4
#define G2D_SRT_TRANS 8

/* How a cell is scaled, turned and moved. */
typedef struct G2dSrtControl {
    int type; /* the values are set only when this is G2D_SRT_ENABLED */
    int scaleX, scaleY;
    short x, y;           /* 0x0c */
    unsigned short rotZ;  /* 0x10 */
    unsigned short flags; /* 0x12: the G2D_SRT_... bits of what was set */
} G2dSrtControl;          /* 0x14 bytes */

#define G2D_CELL_BANK_BOUNDS 1 /* cells are 16 bytes, else 8 */

typedef struct {
    unsigned int src;
    unsigned int size;
} G2dCellTransfer;

typedef struct {
    unsigned int maxSize;
    G2dCellTransfer *cells; /* one per cell */
} G2dCellTransferData;

/* A loaded cell bank; the OBJ data follows the cells. */
typedef struct G2dCellBank {
    unsigned short cellCount;
    unsigned short flags;
    unsigned char *cells;
    int unk08;
    G2dCellTransferData *transfer; /* 0x0c: NULL when pictures are not streamed */
    int unk10;
    void *extendedData;           /* 0x14 */
} G2dCellBank;

#include "text_canvas.h"

#define G2D_HORIZONTAL_CENTER 0x400
#define G2D_HORIZONTAL_RIGHT 0x800

/* ---- 3D ----------------------------------------------------------------------------------- */

typedef struct {
    unsigned int words[4];
} G3dResName;

typedef struct {
    unsigned char testBit;
    unsigned char child[2];
    unsigned char entryIndex;
} G3dDictNode;

/* A named table inside a resource file. */
typedef struct {
    unsigned char unk0;
    unsigned char entryCount;
    unsigned short unk2;
    unsigned short unk4;
    unsigned short entriesOffset; /* 0x06: to the G3dDictEntries, from the dictionary */
    G3dDictNode nodes[1];         /* 0x08 */
} G3dDictionary;

typedef struct {
    unsigned short entrySize;
    unsigned short namesOffset; /* to the G3dResNames, from here */
    unsigned char data[];       /* the entries, entrySize bytes each */
} G3dDictEntries;

/* The header of a resource file. */
typedef struct G3dResFile {
    unsigned int signature;
    unsigned int unk04, unk08;
    unsigned short headerSize; /* 0x0c: the block offsets follow the header */
    unsigned short blockCount; /* 0x0e */
} G3dResFile;

#define G3D_SIGNATURE_BTX0 0x30585442 /* 'BTX0' */

typedef struct G3dModel {
    unsigned int unk00;
    unsigned int sbcOffset;      /* 0x04: the commands */
    unsigned int materialOffset; /* 0x08: to the G3dMaterialSet, from the model */
    unsigned int shapeOffset;
    int envelopeOffset;
    unsigned char unk14;
    unsigned char jointMode;
    unsigned char textureMatrixMode;
    unsigned char unk17;
    unsigned char materialCount; /* 0x18: G3d_SetAllCullModes */
    unsigned char unk19[3];
    unsigned int positionScale, alternatePositionScale;
} G3dModel;

typedef struct {
    unsigned short texDictOffset;  /* to the dictionary of texture names, from here */
    unsigned short plttDictOffset; /* to the dictionary of palette names */
    G3dDictionary materials;       /* 0x04: the data of an entry is the offset of a material */
} G3dMaterialSet;

/* The data of an entry in the texture and palette dictionaries of a model. */
typedef struct {
    unsigned short listOffset; /* to the material numbers, from the G3dMaterialSet */
    unsigned char count;
    unsigned char flags; /* bit 0: bound */
} G3dBindList;

/* A material as the model file holds it. */
typedef struct G3dMaterial {
    unsigned short kind;           /* picks the function of gG3dMaterialFuncs that applies it */
    unsigned char unk02[2];
    unsigned int diffAmb;          /* 0x04 */
    unsigned int specEmi;          /* 0x08 */
    unsigned int polygonAttr;      /* 0x0c */
    unsigned int polygonAttrMask;  /* 0x10: the bits taken from polygonAttr */
    unsigned int texImageParam;    /* 0x14 */
    unsigned short pad18[2];
    unsigned short plttBase;       /* 0x1c */
    unsigned short flags;          /* 0x1e: G3D_MAT_... */
    unsigned short width, height;  /* 0x20: the texture size the model was made for */
    int magW, magH;                /* 0x24: real size over that size, 1.0 = 0x1000 */
} G3dMaterial;                     /* optional texture matrix data follows at 0x2c */

#define G3D_MAT_TEXMTX_USE 0x0001
#define G3D_MAT_TEXMTX_SCALE_ONE 0x0002
#define G3D_MAT_TEXMTX_ROT_ZERO 0x0004
#define G3D_MAT_TEXMTX_TRANS_ZERO 0x0008
#define G3D_MAT_WIREFRAME 0x0020
#define G3D_MAT_EFFECT_MTX 0x2000

/* A material ready to be sent, after animation. */
typedef struct G3dMatResult {
    unsigned int flags; /* G3D_RESULT_... */
    unsigned int diffAmb;
    unsigned int specEmi;
    unsigned int polygonAttr;
    unsigned int texImageParam; /* 0x10 */
    unsigned int plttBase;
    int scaleS, scaleT;            /* 0x18 */
    short rotSin, rotCos;          /* 0x20 */
    int transS, transT;            /* 0x24 */
    unsigned short width, height;  /* 0x2c */
    int magW, magH;                /* 0x30 */
} G3dMatResult;                    /* 0x38 bytes */

#define G3D_RESULT_SCALE_ONE 0x01
#define G3D_RESULT_ROT_ZERO 0x02
#define G3D_RESULT_TRANS_ZERO 0x04
#define G3D_RESULT_TEXMTX 0x08
#define G3D_RESULT_TEXMTX_TO_SEND 0x18 /* 0x08 or 0x10 */
#define G3D_RESULT_WIREFRAME 0x20

typedef struct G3dAnmObj G3dAnmObj;
typedef struct G3dRenderState G3dRenderState;
extern G3dRenderState *gG3dRenderState;
typedef void (*G3dSbcCallback)(G3dRenderState *state);

#define G3D_OBJ_RECORD 0x01       /* becomes G3D_STATE_RECORD */
#define G3D_OBJ_NO_GE_COMMANDS 0x02
#define G3D_OBJ_SKIP_DRAWING 0x04   /* becomes G3D_STATE_SKIP_DRAWING */
#define G3D_OBJ_SKIP_TRANSFORM 0x08 /* becomes G3D_STATE_SKIP_TRANSFORM */
#define G3D_OBJ_HINTS_OLD 0x10    /* the three hint fields have to be made again */

#define G3D_JOINT_SCALE_ONE 0x01
#define G3D_JOINT_ROT_ZERO 0x02
#define G3D_JOINT_TRANS_ZERO 0x04
#define G3D_JOINT_SCALE_FACTOR_ONE 0x08
#define G3D_JOINT_INVERSE_PARENT_SCALE_ONE 0x10

/* The transform of one joint (node), as its animations leave it. */
typedef struct {
    int flags;          /* G3D_JOINT_... */
    int scale[3];       /* 0x04 */
    union {
        struct {
            int scaleFactor[3]; /* Si3d uses the parent scale, Maya its reciprocal. */
            int inverseParentScale[3];
        };
        ScalePair parent; /* 0x10, copied from the parent cache by GetJointScaleSi3d */
        Vec3 parentInverse; /* GetJointScaleMaya copies only the inverse here */
    };
    union { int rotation[9]; Vec3 axes[3]; };    /* 0x28: three axes */
    int translation[3]; /* 0x4c */
} G3dJointResult;       /* 0x58 bytes */

struct G3dAnmObj {
    int unk00, weight, unk08;
    union {
        void (*func)(G3dJointResult *joint, G3dAnmObj *object, int index);
        void (*visibility)(unsigned int *visible, G3dAnmObj *object, unsigned int index);
        int (*material)(G3dMatResult *result, G3dAnmObj *object, int index);
    };
    G3dAnmObj *next;                /* 0x10 */
    unsigned char unk14[5];
    unsigned char count;
    unsigned short map[1];         /* 0x1a: count entries */
};

typedef int G3dBlendMat(G3dMatResult *result, G3dAnmObj *anm, int material);
typedef int G3dBlendJnt(G3dJointResult *result, G3dAnmObj *anm, int node);
typedef int G3dBlendVis(unsigned int *visible, G3dAnmObj *anm, int node);

extern G3dBlendMat *gG3dDefaultBlendMatFunc;
extern G3dBlendJnt *gG3dAnmBlendJntFunc;
extern G3dBlendVis *gG3dDefaultBlendVisFunc;

/* A model with its animations, as NNS_G3dDraw takes it. */
typedef struct G3dRenderObj {
    unsigned int flags; /* G3D_OBJ_... */
    G3dModel *model;
    G3dAnmObj *matAnm;  /* 0x08 */
    G3dBlendMat *matAnmFunc;
    G3dAnmObj *jntAnm;  /* 0x10 */
    G3dBlendJnt *jntAnmFunc; /* 0 when not handled */
    G3dAnmObj *visAnm;  /* 0x18 */
    G3dBlendVis *visAnmFunc; /* asked by NODE when visAnm is set */
    G3dSbcCallback callback; /* 0x20 */
    unsigned char callbackCommand;
    unsigned char callbackTiming;
    unsigned char pad26[2];
    G3dSbcCallback initCallback; /* 0x28: called before the first command */
    void *unk2c;
    unsigned char *sbc; /* 0x30: commands to run instead of the model's */
    G3dJointResult *recordedJoints; /* 0x34 */
    G3dMatResult *recordedMaterials; /* 0x38 */
    unsigned int matHints[2];        /* 0x3c: one bit for each material that is animated */
    unsigned int jntHints[2];        /* 0x44 */
    unsigned int visHints[2];        /* 0x4c */
} G3dRenderObj;

#define G3D_STATE_VISIBLE 0x001      /* the node being drawn shows (guess) */
#define G3D_STATE_TRANSPARENT 0x002  /* the material has alpha 0 */
#define G3D_STATE_VISIBILITY_SET 0x004 /* visibilityNode is set */
#define G3D_STATE_MATERIAL_SET 0x008
#define G3D_STATE_NODE_SET 0x010     /* node is set */
#define G3D_STATE_END 0x020          /* the last command has run */
#define G3D_STATE_SKIP 0x040         /* set by a callback to skip the step that follows */
#define G3D_STATE_RECORD 0x080
#define G3D_STATE_NO_GE_COMMANDS 0x100
#define G3D_STATE_SKIP_DRAWING 0x200 /* most drawing commands only step over their arguments */
#define G3D_STATE_SKIP_TRANSFORM 0x400 /* node transforms are not worked out, only loaded again */

/* Commands of a model's list, as far as they index the callbacks. */
#define G3D_SBC_NOP 0
#define G3D_SBC_RET 1
#define G3D_SBC_NODE 2
#define G3D_SBC_MTX 3
#define G3D_SBC_MAT 4
#define G3D_SBC_SHP 5
#define G3D_SBC_NODE_TRANSFORM 6 /* G3d_RunNodeTransformCommand */
#define G3D_SBC_BB 7
#define G3D_SBC_BBY 8
#define G3D_SBC_CALLDL 10
#define G3D_SBC_ENVMAP 12
#define G3D_SBC_PRJMAP 13

/* What NNS_G3dDraw keeps while it runs the commands. */
struct G3dRenderState {
    unsigned char *pc; /* the command being run */
    G3dRenderObj *renderObj;
    unsigned int flags; /* 0x08: G3D_STATE_... */
    G3dSbcCallback callback[32];
    unsigned char callbackTiming[32]; /* 0x8c: which of a command's points 1, 2, 3 calls it */
    unsigned char visibilityNode;
    unsigned char material; /* 0xad: the present one */
    unsigned char node; /* 0xae: of the present node command */
    unsigned char padaf;
    G3dMatResult *matResult; /* 0xb0 */
    G3dJointResult *jointResult; /* 0xb4: of the node command that runs */
    unsigned int *visibilityResult;
    unsigned int matCached[2]; /* 0xbc: materials whose result is already made */
    unsigned int unitScale[2]; /* 0xc4: one bit per joint with unit scale */
    unsigned int nodeMixCached[2]; /* one bit per joint with cached matrices */
    void *nodeDictionary;     /* at 0x40 in the model */
    unsigned char *materials; /* 0xd8: the G3dMaterialSet */
    unsigned char *shapeDictionary;
    unsigned int positionScale, alternatePositionScale;
    void (*jointScaleFunc)(G3dJointResult *result, const void *data, unsigned char *pc,
        int nodeFlags); /* 0xe8 */
    void (*sendJointSrtFunc)(G3dJointResult *result);
    void (*sendTexMtx)(G3dMatResult *result); /* 0xf0 */
    G3dMatResult tmpMatResult;                /* 0xf4 */
    G3dJointResult tmpJointResult;            /* 0x12c */
    unsigned int tmpVisibilityResult;
}; /* 0x188 bytes */

/* GlbInit writes the last word at 0x260. Some matrices also have their own labels. */
typedef struct {
    union {
        unsigned int words[0x100 / 4];
        struct {
            unsigned int matrixCommands;
            unsigned int projectionMode;
            int projectionMatrix[16]; /* 0x08 */
            unsigned int cameraMode;
            int cameraMatrix[12];     /* 0x4c */
            unsigned int lightVectorCommands;
            unsigned int lightVectors[4];
            unsigned int materialCommands;
            unsigned int diffAmb;     /* 0x94: taken where a material does not give its own */
            unsigned int specEmi;     /* 0x98 */
            unsigned int polygonAttr; /* 0x9c */
            unsigned int viewport;
            unsigned int lightColourCommands;
            unsigned int lightColours[4];
            unsigned int modelCommands;
            int modelRotation[9];     /* 0xbc */
            Vec3 basePosition;
            union { Vec3 baseScale; struct { int scaleX, scaleY, scaleZ; }; };
            unsigned int texImageParam;
            unsigned int flags; /* 0xfc: bits 0 and 1 say how the camera is split between the matrices */
        };
    };
    unsigned int tail[]; /* 0x100 */
} G3dGlobal;

/* A texture resource as the binding functions use it. */
typedef struct G3dTex {
    unsigned char unk00[8];
    unsigned int texKey; /* 0x08: the low half: VRAM address of the textures, in 8-byte units */
    unsigned short texSize; /* 0x0c: in 8-byte units */
    unsigned char unk0e[2];
    unsigned short texFlags; /* 0x10: bit 0: in VRAM */
    unsigned char unk12[2];
    unsigned int texDataOffset; /* 0x14: from the resource */
    unsigned int tex4x4Key;     /* 0x18: the same for the 4x4 compressed ones */
    unsigned short tex4x4Size;  /* 0x1c */
    unsigned char unk1e[2];
    unsigned short tex4x4Flags; /* 0x20 */
    unsigned char unk22[2];
    unsigned int tex4x4DataOffset;  /* 0x24 */
    unsigned int tex4x4IndexOffset; /* 0x28: the palette indices of the 4x4 blocks */
    unsigned int plttKey;           /* 0x2c */
    unsigned short plttSize;        /* 0x30: in 8-byte units */
    unsigned short plttFlags;       /* 0x32: bit 0: in VRAM */
    unsigned short plttDictOffset;  /* 0x34 */
    unsigned char unk36[2];
    unsigned int plttDataOffset; /* 0x38 */
    G3dDictionary texDict;       /* 0x3c */
} G3dTex;

typedef struct {
    unsigned int texImageParam;
    unsigned int size; /* width in bits 0-10, height in bits 11-21 */
} G3dTexDictData;

typedef struct {
    unsigned short offset;
    unsigned short flags; /* bit 0: the address is in other units (four colours) */
} G3dPlttDictData;

/* ---- Sound -------------------------------------------------------------------------------- */

/* Moves a value to a target over a number of frames. */
typedef struct SndFader {
    int start;
    int target;
    int frame;
    int frameCount;
} SndFader;

typedef struct {
    FndList playerList; /* the sequence players that play for it */
    FndList heapList;   /* 0x0c: its free heaps */
    int maxPlayers;     /* 0x18 */
    unsigned int channels; /* 0x1c: mask of the channels allowed, 0 for no limit */
    unsigned char volume;  /* 0x20 */
    unsigned char pad21[3];
} SndPlayerGroup; /* 0x24 bytes */

struct SndHandle;
struct SndSeqPlayer;

/* A heap that one sequence player of a group borrows; its memory follows. */
typedef struct {
    FndLink link;                /* in the group's heapList while free */
    void *heap;                  /* 0x08: the SndHeap */
    struct SndSeqPlayer *player; /* 0x0c: the borrower */
    int groupNo;                 /* 0x10 */
} SndPlayerHeap;

#define SND_SEQPLAYER_STOPPED 0
#define SND_SEQPLAYER_PLAYING 1
#define SND_SEQPLAYER_FADING_OUT 2

typedef struct SndSeqPlayer {
    struct SndHandle *handle;
    SndPlayerGroup *group; /* 0x04 */
    SndPlayerHeap *heap;   /* 0x08 */
    FndLink groupLink;     /* 0x0c */
    FndLink priorityLink;  /* 0x14: in the playing or the free list */
    SndFader fader;        /* 0x1c: volume, 8 fraction bits */
    unsigned char status;  /* 0x2c: SND_SEQPLAYER_... */
    unsigned char started; /* 0x2d: the command tag was processed */
    unsigned char paused;
    unsigned char startPending; /* 0x2f */
    unsigned int commandTag;    /* 0x30 */
    unsigned short seqType;     /* 0x34: 1 sequence, 2 sequence archive */
    unsigned short pad36;
    unsigned short seqNo;    /* 0x38: of the sequence or of the archive */
    unsigned short seqIndex; /* 0x3a: in the archive */
    unsigned char playerNo;  /* 0x3c */
    unsigned char priority;  /* 0x3d */
    short decibel;           /* 0x3e: the volume last sent, in tenths of a decibel */
    unsigned char initialVolume;
    unsigned char volume; /* 0x41 */
    unsigned char pad42[2];
} SndSeqPlayer; /* 0x44 bytes */

#include "sound_handle.h"

/* One sequence of a sequence archive. */
typedef struct {
    unsigned int offset;
    unsigned short bankNo;         /* 0x04 */
    unsigned char volume;          /* 0x06 */
    unsigned char channelPriority; /* 0x07 */
    unsigned char playerPriority;  /* 0x08 */
    unsigned char playerNo;        /* 0x09 */
} SndSeqArcSeqInfo;

/* A sequence that has its own file, NNS_SndArcGetSeqInfo. */
typedef struct {
    unsigned int file;
    unsigned short bankNo;         /* 0x04 */
    unsigned char volume;          /* 0x06 */
    unsigned char channelPriority; /* 0x07 */
    unsigned char playerPriority;  /* 0x08 */
    unsigned char playerNo;        /* 0x09 */
} SndSeqInfo;

/* The file of a sequence or of a sequence archive. */
typedef struct {
    unsigned char unk00[0x18];
    int dataOffset; /* 0x18: to the notes, from the start of the file */
} SndSeqFile;

/* What NNSi_SndArcLoadSeq and NNSi_SndArcLoadBank load if it is not in memory yet. */
#define SND_LOAD_SEQ 1
#define SND_LOAD_BANK 2
#define SND_LOAD_WAVES 4

typedef struct PmCallback {
    void (*func)(void *arg);
    void *arg;
    struct PmCallback *next;
} PmCallback;

#define SND_STRM_SET_UP 1
#define SND_STRM_STARTED 2

/* Called to fill the buffers, one per channel: with status 0 once at set-up, for the whole buffer,
 * then with status 1 for one block at a time. */
typedef void (*SndStrmCallback)(int status, int channelCount, void **buffers, unsigned int length,
    int format, void *arg);

typedef struct SndStrm {
    FndLink link;
    PmCallback sleep;  /* 0x08 */
    PmCallback wake;   /* 0x14 */
    int format;              /* 0x20 */
    unsigned int flags;      /* 0x24: SND_STRM_... */
    int bufferSize;          /* 0x28: per channel */
    int interval;            /* 0x2c: blocks in the buffer (guess) */
    SndStrmCallback callback; /* 0x30 */
    void *callbackArg;       /* 0x34 */
    int curBlock;            /* 0x38 (guess) */
    int volume;              /* 0x3c */
    int alarmNo;             /* 0x40 */
    unsigned int channelMask; /* 0x44 */
    int channelCount;        /* 0x48 */
    unsigned char channelNo[0x24]; /* 0x4c: channelCount of them; where the stream ends is open:
                                    * sound.h gives it only 0x5c bytes */
} SndStrm;                         /* 0x70 bytes as declared (guess) */

typedef struct SndArcStrmPlayer SndArcStrmPlayer;

struct SndArcStrmPlayer {
    SndStrm strm;
    unsigned char unk70[0x78];
    SndFader fader; /* 0xe8 */
    unsigned char unkf8[0x18];
    struct {
        int active : 1;
        int playing : 1;
        int startRequested : 1;
        int fadingOut : 1;
    } flags;          /* 0x110 */
    int unk114;       /* the player is stopped when this is 0 */
    int prepared;     /* 0x118: a requested start waits for this (guess) */
    unsigned char unk11c[4];
    int channelRefs;    /* 0x120: FreeChannel frees the channels on the last release */
    unsigned char unk124[0x28];
    int *unk14c;        /* FreePlayer clears the word it points to */
    int unk150;       /* cleared when a fade out begins */
    int initialVolume;  /* 0x154: 0 to 127, an index into gSndVolumeTenthDb */
    int decibel;        /* 0x158: the volume last set, in tenths of a decibel */
    unsigned char unk15c[8];
    void (*releaseCallback)(SndArcStrmPlayer *player); /* 0x164 */
    int unk168;
    void (*stopCallback)(SndArcStrmPlayer *player); /* 0x16c */
}; /* 0x170 bytes */

#define SND_ARC_STRM_PLAYER_COUNT 4

#define SND_CAPTURE_REVERB 0
#define SND_CAPTURE_EFFECT 1
#define SND_CAPTURE_TYPE_2 2
#define SND_CAPTURE_FORMAT_PCM8 1

typedef void (*SndCaptureCallback)(char *left, char *right, int size, int format, int arg);

/* The one capture that runs: two buffers, left and right. */
typedef struct {
    int active;
    int type;   /* 0x04: SND_CAPTURE_... */
    int format; /* 0x08 */
    char *buffer[2];           /* 0x0c */
    unsigned int bufferSize;   /* 0x14: of each */
    int bytesPerBlock;         /* 0x18 */
    int blockIndex;            /* 0x1c */
    int lockedChannels;        /* 0x20 */
    int timerChannels;         /* 0x24: the channels started and stopped with the capture */
    int captureMask;           /* 0x28 */
    int alarmNo;               /* 0x2c: -1 for none */
    int blocksPerBuffer;       /* 0x30 */
    SndCaptureCallback callback; /* 0x34 */
    int callbackArg;           /* 0x38 */
    SndFader fader;            /* 0x3c: volume, 8 fraction bits */
    int fadingOut;             /* 0x4c */
    int volume;                /* 0x50: the volume last set */
} SndCapture;                  /* 0x54 bytes */

extern SndCapture gNNSi_SndCaptureState;

#define SND_EFFECT_NONE 0
#define SND_EFFECT_SURROUND 1
#define SND_EFFECT_CROSSFEED 2
#define SND_EFFECT_MONO 3

/* Changes the samples in place; state is the SndCaptureEffect. */
typedef void (*SndCaptureProcess)(short *left, short *right, unsigned int size, void *state);

typedef struct {
    int effect; /* SND_EFFECT_... */
    SndCaptureProcess process;  /* 0x04 */
    SndCaptureCallback before;  /* 0x08: called before process, NULL for none */
    int beforeArg;              /* 0x0c */
    SndCaptureCallback after;   /* 0x10: called after it, NULL for none */
    int afterArg;               /* 0x14 */
} SndCaptureEffect;             /* 0x18 bytes */

/* A wave archive in memory: the header, then for each wave its address, or its offset from the
 * start of the archive (below the start of the main memory), then, when its waves are loaded one by one, one file
 * offset per wave. */
typedef struct SndWaveArc {
    unsigned char unk00[8];
    unsigned int fileSize; /* 0x08 */
    unsigned char unk0c[0xc];
    struct SndWaveArcLink *firstLink; /* 0x18: the first bank slot that uses this archive */
    unsigned char unk1c[0x1c];
    unsigned int waveCount; /* 0x38 */
    unsigned int waveOffset[1]; /* 0x3c */
} SndWaveArc;

/* A bank's use of one wave archive, in the list of those that use the same archive. */
typedef struct SndWaveArcLink {
    SndWaveArc *waveArc;
    struct SndWaveArcLink *next; /* 0x04 */
} SndWaveArcLink;

#define SND_WAVE_ARC_HEADER_SIZE 0x3c /* up to waveOffset */

/* A bank: for each instrument its type in the low byte and the offset of its data above it. */
typedef struct SndBank {
    unsigned char unk00[0x18];
    SndWaveArcLink waveArcLink[4]; /* 0x18 */
    unsigned int instCount;     /* 0x38 */
    unsigned int instOffset[1]; /* 0x3c */
} SndBank;

typedef struct {
    unsigned short waveNo;
    unsigned short waveArcSlot; /* of the bank */
    unsigned short unk4;
    unsigned short unk6;
    unsigned short unk8;
} SndInstParam;

typedef struct {
    unsigned char type; /* 1 is a wave of a wave archive */
    unsigned char pad01;
    SndInstParam param; /* 0x02 */
} SndInstData;

/* Where a walk over the instrument entries of a bank has got to. */
typedef struct SndInstCursor {
    unsigned int instNo;
    unsigned int subNo; /* within an instrument of type 16 or 17, which has several entries */
} SndInstCursor;

typedef FsFileId SndFileId; /* the name that src/usa and src/jpn use */

/* The file table of a sound archive. */
typedef struct {
    unsigned int offset; /* in the archive */
    unsigned int size;
    void *address;         /* 0x08: where it is in memory, 0 if it is not */
    unsigned int unk0c;
} SndArcFile;

typedef struct {
    unsigned char unk00[8];
    unsigned int count;  /* 0x08 */
    SndArcFile files[1]; /* 0x0c */
} SndArcFat;

#include "sound_archive.h"

#endif
