#ifndef _xpGrabber_h_
#define _xpGrabber_h_

#include "xpHighlight.h"
#include "xpDCS.h"


#define XPGRAB_NO_HIGHLIGHT		0
#define XPGRAB_BOX_HIGHLIGHT		1
#define XPGRAB_OBJECT_HIGHLIGHT		2


class xpGrabber : public xpDCS
	{
	public:
	 xpGrabber(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual void reset(void);
	 virtual void switchOff(void);
	 virtual void grab(pfTraverser *trav);
	 virtual void release(void);
	 virtual void setGrabbable(int);
	 virtual int isGrabbed(void);
	 virtual int isHighlighted(void);
	 virtual void initBounds(void);
	 virtual void setDynamicBounds(int val=1);
	 virtual void setHighlight(int type,pfNode *obj=NULL);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	private:
	 int grabbable_;
	 int prevButton_;
	 int grabbed_;
	 int highlighted_;
	 pfMatrix grabMat_;
	 pfSwitch *highlightSwitch_;
	 int highlightType_;
	 xpHighlight *highlightBox_;
	 char *highlightObject_;
	 pfBox boundbox_;
	 int dynamicBounds_;
	 void getHighlightType(char *val);
	 void getWandPosition(pfTraverser *trav,pfVec3 & vec);
	 void getWandSeg(pfTraverser *trav,pfSeg & seg);
	 void getWandMatrix(pfTraverser *trav,pfMatrix& m);
	 void getInverseWandMatrix(pfTraverser *trav,pfMatrix& m);
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
