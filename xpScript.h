#ifndef _xpScript_h_
#define _xpScript_h_

#include <Performer/pr/pfList.h>
#include "xpWorld.h"
#include "xpGroup.h"

class xpScript : public xpGroup
	{
	public:
	 xpScript(class xpWorld *world);
	 virtual void loadFile(char *file);
	 virtual void message(char *msgstring,xpNode *from);
	private:
	 class xpWorld *world_;
	 pfList * cues_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
