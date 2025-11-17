#ifndef _xpScene_h_
#define _xpScene_h_

#include "xpSwitch.h"

class xpScene : public xpSwitch
	{
	public:
	 xpScene(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void fadeIn(void);
	 virtual void fadeOut(void);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	 virtual int preDraw(pfTraverser*);
	 virtual int needsPreDraw(void);
	 virtual int postDraw(pfTraverser*);
	 virtual int needsPostDraw(void);
	private:
	 int fadeInFrame_, fadeOutFrame_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
