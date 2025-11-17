#ifndef _xpGroup_h_
#define _xpGroup_h_

#include <Performer/pf/pfGroup.h>
#include "xpNode.h"

class xpGroup : public pfGroup, public xpNode
	{
	public:
	 xpGroup(void);
	private:
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
