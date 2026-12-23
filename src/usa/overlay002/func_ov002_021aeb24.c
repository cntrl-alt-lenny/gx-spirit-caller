#include "../game/ov002_duel.h"
#include <runtime/string_compare.h>

extern int data_ov002_022cd65c[];
extern unsigned data_ov002_022cdb98[];

extern int sscanf(const char *s, const char *format, ...);
extern Ov002CardWord func_ov002_021aea7c(int side, int id);
extern unsigned char data_ov002_022ca780[];
extern unsigned char data_ov002_022ca788[];
extern unsigned char data_ov002_022ca794[];
extern char data_ov002_022ca7a0[];
extern unsigned char data_ov002_022ca7a4[];
extern unsigned char data_ov002_022ca7ac[];
extern unsigned char data_ov002_022ca7b4[];
extern unsigned char data_ov002_022ca7b8[];
extern unsigned char data_ov002_022ca7c0[];
extern unsigned char data_ov002_022ca7c8[];
extern unsigned char data_ov002_022ca7d0[];
extern unsigned char data_ov002_022ca7dc[];
extern unsigned char data_ov002_022ca7e8[];
extern unsigned char data_ov002_022ca7f4[];
extern unsigned char data_ov002_022ca800[];
extern unsigned char data_ov002_022ca80c[];
extern unsigned char data_ov002_022ca818[];
extern unsigned char data_ov002_022ca820[];
extern unsigned char data_ov002_022ca82c[];
extern unsigned char data_ov002_022ca83c[];
extern unsigned char data_ov002_022ca848[];
extern unsigned char data_ov002_022ca850[];
extern unsigned char data_ov002_022ca85c[];
extern unsigned char data_ov002_022ca868[];
extern unsigned char data_ov002_022ca874[];
extern unsigned char data_ov002_022ca87c[];
int func_ov002_021aeb24(char *s) {
 switch (s[0]) {
 case '[':
  if (strncmp((unsigned char *)s,data_ov002_022ca780,5)==0) return 1;
  break;
 case 'T':
  if (strncmp((unsigned char *)s,data_ov002_022ca788,10)==0) data_ov002_022cd65c[4]=s[11]-'0';
  break;
 case 'P':
  if (strncmp((unsigned char *)s,data_ov002_022ca794,8)==0) {
   int side=s[8]-'0'; int n;
   sscanf(s+10,data_ov002_022ca7a0,&n);
   data_ov002_022cf08c.players[side & 1].lifePoints=n;
  } else if (strncmp((unsigned char *)s,data_ov002_022ca7a4,5)==0) {
   switch(s[6]) {
   case 'D': data_ov002_022cf08c.phase=0; data_ov002_022cf08c.turnStep=1; data_ov002_022cf08c.stepState=1; break;
   case 'S': data_ov002_022cf08c.phase=1; data_ov002_022cf08c.turnStep=2; data_ov002_022cf08c.stepState=1; break;
   case 'M': data_ov002_022cf08c.phase=2; data_ov002_022cf08c.turnStep=3; data_ov002_022cf08c.stepState=1; break;
   case 'B': data_ov002_022cf08c.phase=3; data_ov002_022cf08c.turnStep=3; data_ov002_022cf08c.stepState=22; data_ov002_022cf08c.battleStep=1; break;
   case 'E': data_ov002_022cf08c.phase=5; data_ov002_022cf08c.turnStep=4; data_ov002_022cf08c.stepState=1; break;
   }
  }
  break;
 case 'C':
  if (strncmp((unsigned char *)s,data_ov002_022ca7ac,6)==0) {
   switch(s[6]) {
   case 'H': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     sscanf(s+16,data_ov002_022ca7a0,&n);
     data_ov002_022cf08c.players[side & 1].deck[data_ov002_022cf08c.players[side & 1].deckCount]=func_ov002_021aea7c(side,n);
     data_ov002_022cf08c.players[side & 1].deckCount++;
     data_ov002_022cf08c.players[side & 1].handCount++;
    } break; }
   case 'D': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     sscanf(s+16,data_ov002_022ca7a0,&n);
     data_ov002_022cf08c.players[side & 1].deck[data_ov002_022cf08c.players[side & 1].deckCount]=func_ov002_021aea7c(side,n);
     data_ov002_022cf08c.players[side & 1].deckCount++;
    } break; }
   case 'F': {
    int side=s[12]-'0'; int n;
    if(s[13]!='=') {
     sscanf(s+18,data_ov002_022ca7a0,&n);
     data_ov002_022cf08c.players[side & 1].extra[data_ov002_022cf08c.players[side & 1].extraCount]=func_ov002_021aea7c(side,n);
     data_ov002_022cf08c.players[side & 1].extraCount++;
    } break; }
   case 'E': {
    int side=s[13]-'0'; int n;
    if(s[14]!='=') {
     sscanf(s+19,data_ov002_022ca7a0,&n);
     data_ov002_022cf08c.players[side & 1].removed[data_ov002_022cf08c.players[side & 1].removedCount]=func_ov002_021aea7c(side,n);
     data_ov002_022cf08c.players[side & 1].removedCount++;
    } break; }
   case 'G':
    if(s[7]=='r') {
     int side=s[11]-'0'; int n;
     if(s[12]!='=') {
      sscanf(s+17,data_ov002_022ca7a0,&n);
      data_ov002_022cf08c.players[side & 1].grave[data_ov002_022cf08c.players[side & 1].graveCount]=func_ov002_021aea7c(side,n);
      data_ov002_022cf08c.players[side & 1].graveCount++;
     }
    } else {
     int side=s[10]-'0'; int slot;
     sscanf(s+12,data_ov002_022ca7a0,&slot);
     if(strncmp((unsigned char *)(s+15),data_ov002_022ca7b4,1)==0) {
      Ov002Slot *entry = &data_ov002_022cf08c.players[side & 1].slots[slot]; int n;
      sscanf(s+16,data_ov002_022ca7a0,&n);
      entry->card.id=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca7b8,5)==0) {
      Ov002Slot *entry = &data_ov002_022cf08c.players[side & 1].slots[slot]; int n;
      sscanf(s+21,data_ov002_022ca7a0,&n);
      entry->active=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca7c0,5)==0) {
      Ov002Slot *entry = &data_ov002_022cf08c.players[side & 1].slots[slot]; int n;
      sscanf(s+21,data_ov002_022ca7a0,&n);
      entry->value=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca7c8,6)==0) {
      Ov002Slot *entry = &data_ov002_022cf08c.players[side & 1].slots[slot]; int n;
      sscanf(s+22,data_ov002_022ca7a0,&n);
      entry->counter=n;
     }
    }
    break;
   }
  }
  break;
 case 'E':
  if(strncmp((unsigned char *)s,data_ov002_022ca7d0,8)==0) {
   if(s[8]!='=') {
    int n; Ov002Node *event; unsigned count;
    sscanf(s+8,data_ov002_022ca7a0,&n);
    count=data_ov002_022cdb98[3]; event=&data_ov002_022cf08c.nodes[n+1];
    if(count <= (unsigned)(n+1)) count=n+1;
    data_ov002_022cdb98[3]=count;
    if(strncmp((unsigned char *)(s+12),data_ov002_022ca7dc,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca7a0,&n);
     event->pair=(n & 255) | ((unsigned char)(event->pair >> 8) << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca7e8,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca7a0,&n);
     event->pair=(event->pair & 255) | ((unsigned char)n << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca7f4,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca7a0,&n);
     event->pair=n;
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca800,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca7a0,&n);
     event->value=(n & 255) | ((unsigned char)(event->value >> 8) << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca80c,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca7a0,&n);
     event->value=(event->value & 255) | ((unsigned char)n << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca818,4)==0) {
     if(strncmp((unsigned char *)(s+17),data_ov002_022ca820,10)==0) event->kind=1;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca82c,12)==0) event->kind=2;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca83c,8)==0) event->kind=3;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca848,7)==0) event->kind=5;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca850,9)==0) event->kind=6;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca85c,10)==0) event->kind=7;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca868,9)==0) event->kind=10;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca874,5)==0) event->kind=11;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca87c,8)==0) event->kind=13;
    }
   }
  }
  break;
 }
 return 0;
}
