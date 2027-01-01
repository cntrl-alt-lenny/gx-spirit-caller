#include "game/types.h"

/* Bit 0 of a size: the information is the value itself, not the address of a record. */
#define INLINE_INFO 1

typedef struct {
    void (*function)();
    u32 size;                       /* bytes */
    u32 information;
} FunctionRow;

extern const u8 gFunctionInfo_Pformatter[8], gFunctionInfo_Sformatter[8], gFunctionInfo_Strtold[8];
extern const u8 gFunctionInfo_Float2StrWide[8], gFunctionInfo_Wpformatter[8], gFunctionInfo_Ieee754Pow[8];
extern const u8 gFunctionInfo_Dec2Num[8];

extern void abort(), exit(), __exit(), nan(), Runtime_FlushAllStreams(), Assert_Fail();
extern void __flush_buffer(), Runtime_WriteStream(), Runtime_FlushStream(), mbtowc(), wctomb();
extern void mbstowcs(), wcstombs(), memset(), long2str(), longlong2str(), double2hex(), float2str();
extern void __pformatter(), __FileWrite(), __StringWrite(), printf(), vsnprintf(), snprintf();
extern void sprintf(), Runtime_SortArray(), __sformatter(), vsscanf(), sscanf(), Runtime_RaiseSignal();
extern void __strtold(), Runtime_ParseDouble(), Runtime_ParseDoubleValue(), __strtoul(), __strtoull();
extern void strtoul(), strtol(), atol(), wmemcpy(), long2str__wide(), longlong2str__wide();
extern void double2hex__wide(), float2str__wide(), __wpformatter(), __wStringWrite(), swprintf();
extern void vswprintf(), __ieee754_pow(), Runtime_SplitDoubleExponent();
extern void Runtime_ScaleDoubleByPowerOfTwo(), Runtime_Power(), __rounddec(), __ull2dec();
extern void __timesdec(), __str2dec(), __two_exp(), __num2dec_internal(), __num2dec(), __dec2num();
extern void scalbn(), Runtime_ReadConsole(), Runtime_WriteConsole(), __call_static_initializers();
extern void __destroy_global_chain(), Runtime_ExitProcess();

/* 65 functions of the C and runtime libraries in the order of their addresses. */
const FunctionRow gFunctionInfos[65] = {
    { abort, 0x24 | INLINE_INFO, 0x00100000 },
    { exit, 0x4c | INLINE_INFO, 0x00100100 },
    { __exit, 0x128 | INLINE_INFO, 0x00200300 },
    { nan, 0x18 | INLINE_INFO, 0 },
    { Runtime_FlushAllStreams, 0x68 | INLINE_INFO, 0x00403f00 },
    { Assert_Fail, 0x3c | INLINE_INFO, 0x00200100 },
    { __flush_buffer, 0x88 | INLINE_INFO, 0x00200300 },
    { Runtime_WriteStream, 0x2b0 | INLINE_INFO, 0x0060ff00 },
    { Runtime_FlushStream, 0xe8 | INLINE_INFO, 0x00100100 },
    { mbtowc, 0x1c | INLINE_INFO, 0x00100000 },
    { wctomb, 0x1c | INLINE_INFO, 0x00100000 },
    { mbstowcs, 0x88 | INLINE_INFO, 0x00301f00 },
    { wcstombs, 0x78 | INLINE_INFO, 0x00403f00 },
    { memset, 0x14 | INLINE_INFO, 0x00100100 },
    { long2str, 0x24c | INLINE_INFO, 0x0090ff20 },
    { longlong2str, 0x2e0 | INLINE_INFO, 0x00a0ff20 },
    { double2hex, 0x4dc | INLINE_INFO, 0x00f07f20 },
    { float2str, 0x764 | INLINE_INFO, 0x00c0ff20 },
    { __pformatter, 0x824, (u32)gFunctionInfo_Pformatter },
    { __FileWrite, 0x2c | INLINE_INFO, 0x00200300 },
    { __StringWrite, 0x44 | INLINE_INFO, 0x00200300 },
    { printf, 0x118 | INLINE_INFO, 0x00300120 },
    { vsnprintf, 0x68 | INLINE_INFO, 0x00300300 },
    { snprintf, 0x28 | INLINE_INFO, 0x00300020 },
    { sprintf, 0x2c | INLINE_INFO, 0x00300020 },
    { Runtime_SortArray, 0x164 | INLINE_INFO, 0x0070ff00 },
    { __sformatter, 0xd54, (u32)gFunctionInfo_Sformatter },
    { vsscanf, 0x54 | INLINE_INFO, 0x00200000 },
    { sscanf, 0x28 | INLINE_INFO, 0x00300020 },
    { Runtime_RaiseSignal, 0x130 | INLINE_INFO, 0x00200300 },
    { __strtold, 0x124c, (u32)gFunctionInfo_Strtold },
    { Runtime_ParseDouble, 0xe0 | INLINE_INFO, 0x00500f00 },
    { Runtime_ParseDoubleValue, 0x10 | INLINE_INFO, 0 },
    { __strtoul, 0x3e8 | INLINE_INFO, 0x0060ff00 },
    { __strtoull, 0x44c | INLINE_INFO, 0x0080ff00 },
    { strtoul, 0x98 | INLINE_INFO, 0x00600300 },
    { strtol, 0xc8 | INLINE_INFO, 0x00600300 },
    { atol, 0x14 | INLINE_INFO, 0 },
    { wmemcpy, 0x10 | INLINE_INFO, 0 },
    { long2str__wide, 0x250 | INLINE_INFO, 0x0090ff20 },
    { longlong2str__wide, 0x2e4 | INLINE_INFO, 0x00a0ff20 },
    { double2hex__wide, 0x398 | INLINE_INFO, 0x00f07f20 },
    { float2str__wide, 0x64c, (u32)gFunctionInfo_Float2StrWide },
    { __wpformatter, 0x8f0, (u32)gFunctionInfo_Wpformatter },
    { __wStringWrite, 0x40 | INLINE_INFO, 0x00200300 },
    { swprintf, 0x28 | INLINE_INFO, 0x00300020 },
    { vswprintf, 0x70 | INLINE_INFO, 0x00300300 },
    { __ieee754_pow, 0x1188, (u32)gFunctionInfo_Ieee754Pow },
    { Runtime_SplitDoubleExponent, 0xbc | INLINE_INFO, 0x00300120 },
    { Runtime_ScaleDoubleByPowerOfTwo, 0x24c | INLINE_INFO, 0x00300120 },
    { Runtime_Power, 0xc | INLINE_INFO, 0 },
    { __rounddec, 0x40 | INLINE_INFO, 0x00200300 },
    { __ull2dec, 0xcc | INLINE_INFO, 0x0050ff00 },
    { __timesdec, 0x184 | INLINE_INFO, 0x00d0ff00 },
    { __str2dec, 0x9c | INLINE_INFO, 0x00100000 },
    { __two_exp, 0x384 | INLINE_INFO, 0x00b00300 },
    { __num2dec_internal, 0x180 | INLINE_INFO, 0x00e01f00 },
    { __num2dec, 0xa8 | INLINE_INFO, 0x00200300 },
    { __dec2num, 0x624, (u32)gFunctionInfo_Dec2Num },
    { scalbn, 0x2c | INLINE_INFO, 0x00200100 },
    { Runtime_ReadConsole, 0x50 | INLINE_INFO, 0x00300f00 },
    { Runtime_WriteConsole, 0x34 | INLINE_INFO, 0x00200700 },
    { __call_static_initializers, 0x2c | INLINE_INFO, 0x00100100 },
    { __destroy_global_chain, 0x44 | INLINE_INFO, 0x00200300 },
    { Runtime_ExitProcess, 0xc | INLINE_INFO, 0 },
};
