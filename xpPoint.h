#ifndef _xpPoint_h_
#define _xpPoint_h_

#include "xpGroup.h"

class xpPoint : public xpGroup
	{
	public:
	 xpPoint(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void message(char *message,xpNode *from);
	 pfVec3 worldPosition(void);
	 pfVec3 localPosition(pfTraverser *);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	private:
	 pfVec3 pos_, worldPos_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
