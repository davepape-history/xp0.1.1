#ifndef _xpWandTrigger_h_
#define _xpWandTrigger_h_

#include "xpTrigger.h"

#define XPWANDTRIGGER_ENTER	0
#define XPWANDTRIGGER_LEAVE	1
#define XPWANDTRIGGER_BUTTON1	2
#define XPWANDTRIGGER_BUTTON2	3
#define XPWANDTRIGGER_BUTTON3	4
#define XPWANDTRIGGER_BUTTON4	5


class xpWandTrigger : public xpTrigger
	{
	public:
	 xpWandTrigger(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void reset(void);
	 virtual void switchOff(void);
	protected:
	 virtual void checkEvents(pfTraverser *trav,int *occurred);
	private:
	 int prevButtonState_[4];
	 int prevContains_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
