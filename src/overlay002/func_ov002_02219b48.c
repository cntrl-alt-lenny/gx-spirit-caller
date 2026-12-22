typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 rest:10;
 u16 pad4:2; u16 flag:1; u16 pad4a:3; u16 value:9; u16 pad4b:1;
} Obj;
struct Slot { u32 lo:13; u32 b:1; u32 mid:8; u32 a:8; u32 hi:2; };
struct Entry { struct Slot s; char pad[16]; };
struct Player { char pad[0x30]; struct Entry slots[5]; char tail[0x7d4]; };
extern struct Player data_ov002_022cf16c[];
extern void func_ov002_02254efc(int a, int b);
int func_ov002_02219b48(Obj *self) {
 if (self->flag) return 0;
 if (self->value != data_ov002_022cf16c[self->side & 1].slots[self->slot].s.a * 2 + data_ov002_022cf16c[self->side & 1].slots[self->slot].s.b) return 0;
 func_ov002_02254efc(self->side, self->slot);
 return 0;
}
