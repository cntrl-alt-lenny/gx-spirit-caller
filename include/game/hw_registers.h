/* game/hw_registers.h: the hardware registers of the main processor that the game uses.
 *
 * The registers and their bits are public knowledge (GBATEK). REG_... is an access of the register's
 * own width, REG_DB_... the same register of the sub engine. REG_ADDR_... is only the number: for
 * code that computes an address, passes it on, or needs another width or an access that is not
 * volatile to match. Plain C types only, because our files define u32 in two ways. */
#ifndef GAME_HW_REGISTERS_H_
#define GAME_HW_REGISTERS_H_

/* The main 2D engine: what it shows, and the line that is drawn now */
#define REG_ADDR_DISPCNT 0x04000000
#define REG_DISPCNT (*(volatile unsigned int *)0x04000000)
#define REG_DISPSTAT (*(volatile unsigned short *)0x04000004)
#define REG_VCOUNT (*(volatile unsigned short *)0x04000006)

/* Its layers: control, and scrolling (across in the low half, down in the high half) */
#define REG_ADDR_BG0CNT 0x04000008
#define REG_BG0CNT (*(volatile unsigned short *)0x04000008)
#define REG_BG1CNT (*(volatile unsigned short *)0x0400000a)
#define REG_BG2CNT (*(volatile unsigned short *)0x0400000c)
#define REG_BG3CNT (*(volatile unsigned short *)0x0400000e)
#define REG_BG0OFS (*(volatile unsigned int *)0x04000010)
#define REG_BG1OFS (*(volatile unsigned int *)0x04000014)
#define REG_BG2OFS (*(volatile unsigned int *)0x04000018)
#define REG_BG3OFS (*(volatile unsigned int *)0x0400001c)

/* The matrices of layers 2 and 3: PA to PD, then the start X and Y. PA and PD are the scales. */
#define REG_ADDR_BG2PA 0x04000020
#define REG_BG2PA (*(volatile unsigned short *)0x04000020)
#define REG_BG2PD (*(volatile unsigned short *)0x04000026)
#define REG_ADDR_BG3PA 0x04000030
#define REG_BG3PA (*(volatile unsigned short *)0x04000030)
#define REG_BG3PD (*(volatile unsigned short *)0x04000036)

/* Its windows: the edges, then what is seen inside and outside */
#define REG_WIN0H (*(volatile unsigned short *)0x04000040)
#define REG_WIN1H (*(volatile unsigned short *)0x04000042)
#define REG_WIN0V (*(volatile unsigned short *)0x04000044)
#define REG_WIN1V (*(volatile unsigned short *)0x04000046)
#define REG_ADDR_WININ 0x04000048
#define REG_WININ (*(volatile unsigned short *)0x04000048)
#define REG_WINOUT (*(volatile unsigned short *)0x0400004a)

/* Its effects. The size of the mosaic: the lower four bits across, the upper ones down. */
#define REG_MOSAIC_BG (*(volatile unsigned char *)0x0400004c)
#define REG_MOSAIC_OBJ (*(volatile unsigned char *)0x0400004d)
#define REG_BLDCNT (*(volatile unsigned short *)0x04000050)
#define REG_BLDALPHA (*(volatile unsigned short *)0x04000052)
#define REG_MASTER_BRIGHT (*(volatile unsigned short *)0x0400006c)

/* The sub 2D engine, in the same order */
#define REG_ADDR_DB_DISPCNT 0x04001000
#define REG_DB_DISPCNT (*(volatile unsigned int *)0x04001000)
#define REG_DB_BG0CNT (*(volatile unsigned short *)0x04001008)
#define REG_DB_BG1CNT (*(volatile unsigned short *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile unsigned short *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile unsigned short *)0x0400100e)
#define REG_ADDR_DB_BG0OFS 0x04001010
#define REG_DB_BG0OFS (*(volatile unsigned int *)0x04001010)
#define REG_DB_BG1OFS (*(volatile unsigned int *)0x04001014)
#define REG_DB_BG2OFS (*(volatile unsigned int *)0x04001018)
#define REG_DB_BG3OFS (*(volatile unsigned int *)0x0400101c)
#define REG_ADDR_DB_BG2PA 0x04001020
#define REG_DB_BG2PA (*(volatile unsigned short *)0x04001020)
#define REG_DB_BG2PD (*(volatile unsigned short *)0x04001026)
#define REG_ADDR_DB_BG3PA 0x04001030
#define REG_DB_BG3PA (*(volatile unsigned short *)0x04001030)
#define REG_DB_BG3PD (*(volatile unsigned short *)0x04001036)
#define REG_DB_WIN0H (*(volatile unsigned short *)0x04001040)
#define REG_DB_WIN1H (*(volatile unsigned short *)0x04001042)
#define REG_DB_WIN0V (*(volatile unsigned short *)0x04001044)
#define REG_DB_WIN1V (*(volatile unsigned short *)0x04001046)
#define REG_ADDR_DB_WININ 0x04001048
#define REG_DB_WININ (*(volatile unsigned short *)0x04001048)
#define REG_DB_WINOUT (*(volatile unsigned short *)0x0400104a)
#define REG_DB_MOSAIC_BG (*(volatile unsigned char *)0x0400104c)
#define REG_DB_MOSAIC_OBJ (*(volatile unsigned char *)0x0400104d)
#define REG_DB_BLDCNT (*(volatile unsigned short *)0x04001050)
#define REG_DB_BLDALPHA (*(volatile unsigned short *)0x04001052)
#define REG_DB_MASTER_BRIGHT (*(volatile unsigned short *)0x0400106c)

/* DMA. Each channel has 12 bytes: source, destination and control. Then one word for each channel,
 * the source when memory is filled. */
#define REG_ADDR_DMA0SAD 0x040000b0
#define REG_DMA0SAD (*(volatile unsigned int *)0x040000b0)
#define REG_ADDR_DMA0CNT 0x040000b8
#define REG_ADDR_DMA0FILL 0x040000e0

/* Timers: the count (written: where it starts) and the control */
#define REG_TM0CNT_L (*(volatile unsigned short *)0x04000100)
#define REG_TM0CNT_H (*(volatile unsigned short *)0x04000102)
#define REG_TM1CNT_L (*(volatile unsigned short *)0x04000104)
#define REG_TM1CNT_H (*(volatile unsigned short *)0x04000106)

/* The buttons, except X and Y; a bit is 0 while its button is down */
#define REG_KEYINPUT (*(volatile unsigned short *)0x04000130)

/* Messages to and from the other processor: four bits each way, and a queue of words each way */
#define REG_IPCSYNC (*(volatile unsigned short *)0x04000180)
#define REG_IPCFIFOCNT (*(volatile unsigned short *)0x04000184)
#define IPCFIFOCNT_SEND_FULL 2
#define IPCFIFOCNT_SEND_CLEAR 8
#define IPCFIFOCNT_RECV_EMPTY 0x100
#define IPCFIFOCNT_RECV_IRQ 0x400           /* an interrupt when a word arrives */
#define IPCFIFOCNT_ERROR 0x4000             /* write 1 to clear it */
#define IPCFIFOCNT_ENABLE 0x8000
#define REG_IPCFIFOSEND (*(volatile unsigned int *)0x04000188)
#define REG_IPCFIFORECV (*(volatile unsigned int *)0x04100000)

/* The game card: the high byte of AUXSPICNT, the control of a transfer, the eight bytes of a
 * command, and the data that comes back */
#define REG_AUXSPICNT_H (*(volatile unsigned char *)0x040001a1)
#define REG_ADDR_ROMCTRL 0x040001a4
#define REG_ROMCTRL (*(volatile unsigned int *)0x040001a4)
#define ROMCTRL_DATA_READY 0x800000
#define ROMCTRL_BUSY 0x80000000             /* written: starts the transfer */
#define REG_CARD_COMMAND(n) (*(volatile unsigned char *)(0x040001a8 + (n)))
#define REG_ADDR_CARD_DATA 0x04100010
#define REG_CARD_DATA (*(volatile unsigned int *)0x04100010)

/* Memory: who may use the two slots and who goes first, then the VRAM banks and the shared RAM */
#define REG_EXMEMCNT (*(volatile unsigned short *)0x04000204)
#define EXMEMCNT_CARTRIDGE_ARM7 0x80        /* the slot for Game Boy Advance games */
#define EXMEMCNT_CARD_ARM7 0x800            /* the slot for DS cards */
#define REG_WRAMCNT (*(volatile unsigned char *)0x04000247)     /* not a VRAM bank */
#ifndef REG_VRAMCNT_ABCD /* the USA and JPN versions have the banks in their own vram_banks.h */
#define REG_VRAMCNT_ABCD (*(volatile unsigned int *)0x04000240) /* A to D at once */
#define REG_VRAMCNT_A (*(volatile unsigned char *)0x04000240)
#define REG_VRAMCNT_B (*(volatile unsigned char *)0x04000241)
#define REG_VRAMCNT_C (*(volatile unsigned char *)0x04000242)
#define REG_VRAMCNT_D (*(volatile unsigned char *)0x04000243)
#define REG_VRAMCNT_E (*(volatile unsigned char *)0x04000244)
#define REG_VRAMCNT_F (*(volatile unsigned char *)0x04000245)
#define REG_VRAMCNT_G (*(volatile unsigned char *)0x04000246)
#define REG_VRAMCNT_HI (*(volatile unsigned short *)0x04000248) /* H and I at once */
#define REG_VRAMCNT_H (*(volatile unsigned char *)0x04000248)
#define REG_VRAMCNT_I (*(volatile unsigned char *)0x04000249)
#endif

/* Interrupts: all on or off, the ones that are on, the ones that wait */
#define REG_IME (*(volatile unsigned short *)0x04000208)
#define REG_IE (*(volatile unsigned int *)0x04000210)
#define REG_IF (*(volatile unsigned int *)0x04000214)

/* The divider and the square root unit. The numbers have 64 bits, the root has 32. */
#define REG_DIVCNT (*(volatile unsigned short *)0x04000280)
#define DIVCNT_BUSY 0x8000
#define REG_ADDR_DIV_NUMER 0x04000290
#define REG_DIV_NUMER (*(volatile long long *)0x04000290)
#define REG_ADDR_DIV_DENOM 0x04000298
#define REG_DIV_DENOM (*(volatile long long *)0x04000298)
#define REG_ADDR_DIV_RESULT 0x040002a0
#define REG_DIV_RESULT (*(volatile long long *)0x040002a0)
#define REG_ADDR_DIVREM_RESULT 0x040002a8
#define REG_SQRTCNT (*(volatile unsigned short *)0x040002b0)
#define SQRTCNT_BUSY 0x8000
#define REG_SQRT_RESULT (*(volatile unsigned int *)0x040002b4)
#define REG_SQRT_PARAM (*(volatile long long *)0x040002b8)

/* The start of the system (bit 0: it is over), and the power of the screens and the engines */
#define REG_POSTFLG (*(volatile unsigned short *)0x04000300)
#define REG_POWCNT1 (*(volatile unsigned short *)0x04000304)

/* The 3D engine: settings of the picture */
#define REG_DISP3DCNT (*(volatile unsigned short *)0x04000060)
#define REG_ADDR_EDGE_COLOR 0x04000330      /* eight colours of two bytes */
#define REG_CLEAR_COLOR (*(volatile unsigned int *)0x04000350)
#define REG_CLEAR_DEPTH (*(volatile unsigned short *)0x04000354)
#define REG_CLRIMAGE_OFFSET (*(volatile unsigned short *)0x04000356)
#define REG_FOG_COLOR (*(volatile unsigned int *)0x04000358)
#define REG_FOG_OFFSET (*(volatile unsigned short *)0x0400035c)
#define REG_ADDR_FOG_TABLE 0x04000360       /* 32 bytes; the 32 toon colours follow */

/* The 3D engine: its commands. Packed commands and their values go to GXFIFO; a write to one of the
 * others is that command with one value. */
#define REG_ADDR_GXFIFO 0x04000400
#define REG_GXFIFO (*(volatile unsigned int *)0x04000400)
#define REG_MTX_MODE (*(volatile unsigned int *)0x04000440)     /* which matrix the next ones change */
#define REG_MTX_PUSH (*(volatile unsigned int *)0x04000444)
#define REG_MTX_POP (*(volatile unsigned int *)0x04000448)
#define REG_MTX_STORE (*(volatile unsigned int *)0x0400044c)
#define REG_MTX_RESTORE (*(volatile unsigned int *)0x04000450)
#define REG_MTX_IDENTITY (*(volatile unsigned int *)0x04000454)
#define REG_ADDR_MTX_LOAD_4X4 0x04000458
#define REG_MTX_LOAD_4X4 (*(volatile unsigned int *)0x04000458)
#define REG_MTX_LOAD_4X3 (*(volatile unsigned int *)0x0400045c)
#define REG_MTX_SCALE (*(volatile unsigned int *)0x0400046c)
#define REG_MTX_TRANS (*(volatile unsigned int *)0x04000470)
#define REG_COLOR (*(volatile unsigned int *)0x04000480)        /* of the next points */
#define REG_NORMAL (*(volatile unsigned int *)0x04000484)
#define REG_TEXCOORD (*(volatile unsigned int *)0x04000488)
#define REG_VTX_16 (*(volatile unsigned int *)0x0400048c)       /* a point: X and Y, then Z */
#define REG_POLYGON_ATTR (*(volatile unsigned int *)0x040004a4)
#define REG_TEXIMAGE_PARAM (*(volatile unsigned int *)0x040004a8)
#define REG_PLTT_BASE (*(volatile unsigned int *)0x040004ac)
#define REG_DIF_AMB (*(volatile unsigned int *)0x040004c0)      /* diffuse and ambient colour */
#define REG_SPE_EMI (*(volatile unsigned int *)0x040004c4)      /* specular and emission colour */
#define REG_LIGHT_VECTOR (*(volatile unsigned int *)0x040004c8)
#define REG_LIGHT_COLOR (*(volatile unsigned int *)0x040004cc)
#define REG_SHININESS (*(volatile unsigned int *)0x040004d0)
#define REG_BEGIN_VTXS (*(volatile unsigned int *)0x04000500)
#define REG_END_VTXS (*(volatile unsigned int *)0x04000504)
#define REG_SWAP_BUFFERS (*(volatile unsigned int *)0x04000540)
#define REG_VIEWPORT (*(volatile unsigned int *)0x04000580)

/* The 3D engine: its state, and matrices that can be read */
#define REG_ADDR_GXSTAT 0x04000600
#define REG_GXSTAT (*(volatile unsigned int *)0x04000600)
#define GXSTAT_STACK_BUSY 0x4000
#define GXSTAT_STACK_ERROR 0x8000           /* write 1 to clear it */
#define GXSTAT_BUSY 0x08000000
#define REG_DISP_1DOT_DEPTH (*(volatile unsigned short *)0x04000610)
#define REG_ADDR_CLIPMTX_RESULT 0x04000640  /* 16 words */
#define REG_ADDR_VECMTX_RESULT 0x04000680   /* 9 words */

#endif /* GAME_HW_REGISTERS_H_ */
