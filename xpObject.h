#ifndef _xpObject_h_
#define _xpObject_h_

#include "xpGrabber.h"
#include "xpGroup.h"

class xpObject : public xpGroup
	{
	public:
	 xpObject(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual int preDraw(pfTraverser*);
	 virtual int needsPreDraw(void);
	 virtual int postDraw(pfTraverser*);
	 virtual int needsPostDraw(void);
	 xpGrabber * grabber(void);
	protected:
	 int isWall_, isFloor_, isDraw_, isGrab_, isTransparent_, isWireframe_;
	 int doCache_;
	 xpGrabber *grabber_;
	 void makeGrabDCS(void);
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
