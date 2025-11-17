#ifndef _xpTransform_h_
#define _xpTransform_h_

#include <Performer/pf/pfDCS.h>
#include "xpNode.h"

class xpTransform : public pfDCS, public xpNode
	{
	public:
	 xpTransform(void);
	 virtual void parseOption(char *tag,char *val);
	private:
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
