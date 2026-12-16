extern void func_02006110(int *, int *);
extern unsigned int func_02006164(void);
extern unsigned int func_0200617c(void);
extern unsigned int func_02006194(void);
extern int func_020b3870(int, int);
typedef struct { short left, top, right, bottom; } Rect;
typedef struct {
    int mode, value, max, page, offset;
    int active, action, timer, x, y, saved_offset, saved_value, last_value;
    Rect track, dec, inc, thumb, end;
} State;
#define inside(r,x,y) (*(x)>=(r)->left && *(x)<=(r)->right && *(y)>=(r)->top && *(y)<=(r)->bottom)
static inline int position(State *p, int value) {
    if(p->mode==0) {
        short a=p->thumb.top, b=p->end.top;
        return a+func_020b3870((b-a)*value,p->max);
    } else {
        short a=p->thumb.left, b=p->end.left;
        return a+func_020b3870((b-a)*value,p->max);
    }
}
static inline int current(State *p,int mode) {
    if(mode==0) {
        short a=p->thumb.top, b=p->end.top;
        return a+func_020b3870((b-a)*p->value,p->max);
    } else {
        short a=p->thumb.left, b=p->end.left;
        return a+func_020b3870((b-a)*p->value,p->max);
    }
}
static inline void tick(State *p) {
    p->timer++;
    if(p->timer > 20) p->timer -= 3;
}
int func_ov005_021aa4d0(void *state) {
    State *p=state;
    int x,y;
    int mx,my;
    if(!func_02006194() && !func_0200617c()) return 1;
    func_02006110(&x,&y);
    if(p->active == 0) {
        if(func_02006164()) {
            
    int lowerY, lowerX, hit, mode, topY, leftX;
    mode=p->mode;
    hit=0;
    if(mode==0) {
        int left=p->thumb.left;
        int cross;
        lowerY=0;
        cross=0;
        if(x>=left && x<=p->thumb.right) cross=1;
        if(cross) {
            int bound;
            if(mode==0) {
                topY=p->thumb.top;
                bound=topY+func_020b3870((p->end.top-topY)*p->value,p->max);
            } else bound=left+func_020b3870((p->end.left-left)*p->value,p->max);
            if(y>=bound) lowerY=1;
        }
        if(lowerY) {
            int bound;
            if(mode==0) {
                int top=p->thumb.top;
                bound=top+func_020b3870((p->end.top-top)*p->value,p->max);
            } else bound=left+func_020b3870((p->end.left-left)*p->value,p->max);
            if(y<=p->thumb.bottom+bound-p->thumb.top) hit=1;
        }
    } else {
        int top=p->thumb.top;
        int cross;
        lowerX=0;
        cross=0;
        if(y>=top && y<=p->thumb.bottom) cross=1;
        if(cross) {
            int bound;
            if(mode==0) bound=top+func_020b3870((p->end.top-top)*p->value,p->max);
            else {
                leftX=p->thumb.left;
                bound=leftX+func_020b3870((p->end.left-leftX)*p->value,p->max);
            }
            if(x>=bound) lowerX=1;
        }
        if(lowerX) {
            int bound;
            if(mode==0) bound=top+func_020b3870((p->end.top-top)*p->value,p->max);
            else {
                int left=p->thumb.left;
                bound=left+func_020b3870((p->end.left-left)*p->value,p->max);
            }
            if(x<=p->thumb.right+bound-p->thumb.left) hit=1;
        }
    }
    if(hit) {
                p->action=1;
                p->x=x;
                p->y=y;
                p->saved_offset=p->offset;
                p->saved_value=p->value;
                p->last_value=p->value;
            } else if((mx=x)>=p->dec.left && mx<=p->dec.right && (my=y)>=p->dec.top && my<=p->dec.bottom) {
                p->action=2;
            } else if(x>=p->inc.left && x<=p->inc.right && y>=p->inc.top && y<=p->inc.bottom) {
                p->action=3;
            } else if(mx>=p->track.left && mx<=p->track.right && (my=y)>=p->track.top && my<=p->track.bottom) {
                p->action = (mode==0 ? my:mx) < current(p,mode) ? 4 : 5;
            } else p->action=0;
            if(p->action != 0) {p->active=1; p->timer=0;}
        }
    } else {
        if(!func_02006194()) { p->action=0; p->active=0; }
    }
    if(p->active != 0) {
        switch(p->action) {
        case 1: {
            int max, delta, span, base, mode, start;
            mode=p->mode;
            delta=mode==0 ? y-p->y : x-p->x;
            span=mode==0 ? p->end.top-p->thumb.top : p->end.left-p->thumb.left;
            max = mode==0 ?
                (start=p->thumb.top, max=p->max, base=start+func_020b3870((p->end.top-start)*p->saved_value,max), max) :
                (start=p->thumb.left, max=p->max, base=start+func_020b3870((p->end.left-start)*p->saved_value,max), max);
            if(base+delta < (mode==0 ? p->thumb.top:p->thumb.left))
                delta=(mode==0 ? p->thumb.top:p->thumb.left)-base;
            {
                int limit;
                if(mode==0) {
                    short a=p->thumb.top,b=p->end.top;
                    limit=a+func_020b3870((b-a)*max,max);
                } else {
                    short a=p->thumb.left,b=p->end.left;
                    limit=a+func_020b3870((b-a)*max,max);
                }
                if(base+delta>limit) {
                    if(mode==0) {
                        short a=p->thumb.top,b=p->end.top;
                        limit=a+func_020b3870((b-a)*max,max);
                    } else {
                        short a=p->thumb.left,b=p->end.left;
                        limit=a+func_020b3870((b-a)*max,max);
                    }
                    delta=limit-base;
                }
            }
            {
                int step,v,origin,moved;
                if(mode==0) {
                    short a=p->thumb.top,b=p->end.top;
                    step=a+func_020b3870(b-a,max);
                } else {
                    short a=p->thumb.left,b=p->end.left;
                    step=a+func_020b3870(b-a,max);
                }
                moved = base + delta;
                if(mode==0) origin=p->thumb.top;
                else origin=p->thumb.left;
                step -= origin;
                if(mode==0) origin=p->thumb.top;
                else origin=p->thumb.left;
                v=func_020b3870((moved+step/2-origin)*max,span);
                if(v != p->last_value) {
                    p->last_value=v; p->value=v;
                    p->offset=p->saved_offset-(v-p->saved_value);
                }
            }
            break;
        }
        case 2:
            if((mx=x)>=p->dec.left && mx<=p->dec.right && (my=y)>=p->dec.top && my<=p->dec.bottom) {
                if((p->timer==0 || p->timer==20) && p->value>0) {p->value--; p->offset++;}
                tick(p);
            }
            break;
        case 3:
            if(x>=p->inc.left && x<=p->inc.right && y>=p->inc.top && y<=p->inc.bottom) {
                if((p->timer==0 || p->timer==20) && p->value<p->max) {p->value++; p->offset--;}
                tick(p);
            }
            break;
        case 4:
            if((mx=x)>=p->track.left && mx<=p->track.right && (my=y)>=p->track.top && my<=p->track.bottom) {
                int old;
                int hit;
                                if(p->mode==0) {
                    int pos;
                    if(p->mode==0) {
                        int a=p->thumb.top,b=p->end.top;
                        old=p->value;
                        pos=a+func_020b3870((b-a)*old,p->max);
                    } else {
                        int a=p->thumb.left,b=p->end.left;
                        old=p->value;
                        pos=a+func_020b3870((b-a)*old,p->max);
                    }
                    hit=my<pos;
                } else {
                    int pos;
                    if(p->mode==0) {
                        int a=p->thumb.top,b=p->end.top;
                        old=p->value;
                        pos=a+func_020b3870((b-a)*old,p->max);
                    } else {
                        int a=p->thumb.left,b=p->end.left;
                        old=p->value;
                        pos=a+func_020b3870((b-a)*old,p->max);
                    }
                    hit=mx<pos;
                }
                if(hit) {
                    if((p->timer==0 || p->timer==20) && old>0) {
                        p->value-=p->page;
                        if(p->value<0) p->value=0;
                        p->offset-=p->value-old;
                    }
                    tick(p);
                }
            }
            break;
        case 5:
            if((mx=x)>=p->track.left && mx<=p->track.right && (my=y)>=p->track.top && my<=p->track.bottom) {
                int max;
                int old;
                int hit;
                                if(p->mode==0) {
                    int pos;
                    if(p->mode==0) {
                        int a=p->thumb.top,b=p->end.top;
                        old=p->value; max=p->max;
                        pos=a+func_020b3870((b-a)*old,max);
                    } else {
                        int a=p->thumb.left,b=p->end.left;
                        old=p->value; max=p->max;
                        pos=a+func_020b3870((b-a)*old,max);
                    }
                    hit=my>p->thumb.bottom+pos-p->thumb.top;
                } else {
                    int pos;
                    if(p->mode==0) {
                        int a=p->thumb.top,b=p->end.top;
                        old=p->value; max=p->max;
                        pos=a+func_020b3870((b-a)*old,max);
                    } else {
                        int a=p->thumb.left,b=p->end.left;
                        old=p->value; max=p->max;
                        pos=a+func_020b3870((b-a)*old,max);
                    }
                    hit=mx>p->thumb.right+pos-p->thumb.left;
                }
                if(hit) {
                    if((p->timer==0 || p->timer==20) && old<max) {
                        p->value+=p->page;
                        if(p->value>=p->max) p->value=p->max;
                        p->offset-=p->value-old;
                    }
                    tick(p);
                }
            }
            break;
        }
    }
    return 1;
}
