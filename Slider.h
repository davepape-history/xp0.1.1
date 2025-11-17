#ifndef _Slider_h_
#define _Slider_h_

#include "xpDCS.h"

class Slider : public xpDCS
	{
	public:
	 Slider(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *root,pfList *nodeList);
	 virtual void message(char *msgstring,xpNode *from);
	 virtual void reset(void);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	 virtual void start(void);
	private:
	 pfVec3 startPos_, endPos_;
	 int active_;
	 float startTime_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
