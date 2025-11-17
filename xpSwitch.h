#ifndef _xpSwitch_h_
#define _xpSwitch_h_

#include <Performer/pf/pfSwitch.h>
#include "xpNode.h"

class xpSwitch : public pfSwitch, public xpNode
	{
	public:
	 xpSwitch(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual void message(char *message,xpNode *from);
	 virtual void reset(void);
	 virtual void toggle(void);
	 virtual void on(void);
	 virtual void off(void);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	private:
	 virtual void selectChild(char *name);
	 virtual void turnOffChildren(void);
	 int initVal_;
	 int newVal_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
