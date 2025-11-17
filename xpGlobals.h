#ifndef _xp_h_
#define _xp_h_


#define XP_ISECT_ALLMASK	(1 << 0)
#define XP_ISECT_WALLMASK	(1 << 1)
#define XP_ISECT_FLOORMASK	(1 << 2)
#define XP_ISECT_GRABMASK	(1 << 3)
#define XP_ISECT_TRIGGERMASK	(1 << 4)


extern int xpDebug;

extern int xpParserLineNumber;
extern char *xpParserFile;

extern class xpWorld * xpWorldPointer;

extern class dpfSoundServer *xpVSS;


extern int xpKeyPressed(int key,int *prevVal);


#endif
