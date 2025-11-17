#ifndef _xpLight_h_
#define _xpLight_h_

#include <Performer/pf/pfLightSource.h>
#include "xpNode.h"

class xpLight : public pfLightSource, public xpNode
	{
	public:
	 xpLight(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void message(char *msgstring,xpNode *from);
	private:
	 float colorR_, colorG_, colorB_;
	 float x_, y_, z_, w_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
