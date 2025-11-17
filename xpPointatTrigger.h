#ifndef _xpPointatTrigger_h_
#define _xpPointatTrigger_h_

#include "xpTrigger.h"

#define XPPOINTATTRIGGER_ENTER	0
#define XPPOINTATTRIGGER_LEAVE	1
#define XPPOINTATTRIGGER_BUTTON1	2
#define XPPOINTATTRIGGER_BUTTON2	3
#define XPPOINTATTRIGGER_BUTTON3	4
#define XPPOINTATTRIGGER_BUTTON4	5


class xpPointatTrigger : public xpTrigger
	{
	public:
	 xpPointatTrigger(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void reset(void);
	 virtual void switchOff(void);
	protected:
	 virtual void checkEvents(pfTraverser *trav,int *occurred);
	private:
	 int prevButtonState_[4];
	 int prevPointat_;
	 float distance_;
	 int testPoint(pfTraverser *);
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
