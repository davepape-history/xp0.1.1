#ifndef _xpUserTrigger_h_
#define _xpUserTrigger_h_

#include "xpTrigger.h"

#define XPUSERTRIGGER_ENTER	0
#define XPUSERTRIGGER_LEAVE	1


class xpUserTrigger : public xpTrigger
	{
	public:
	 xpUserTrigger(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void reset(void);
	 virtual void switchOff(void);
	protected:
	 virtual void checkEvents(pfTraverser *trav,int *occurred);
	private:
	 int prevContains_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
