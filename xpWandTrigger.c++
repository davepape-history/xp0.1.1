#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <dpfSphere.h>
#include <pfcave.h>
#include "xpGlobals.h"
#include "xpWandTrigger.h"

pfType *xpWandTrigger::classType_ = NULL; 

void xpWandTrigger::init(void)
{
 if (classType_ == NULL)
	{
        xpTrigger::init();
        classType_ =  new pfType(xpTrigger::getClassType(), "xpWandTrigger");
	}
}


xpWandTrigger::xpWandTrigger(void)
{
 int i;
 setType(classType_);  // set the Performer type of this instance
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevContains_ = 0;
}



void xpWandTrigger::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"entermessage"))
	addEvent(XPWANDTRIGGER_ENTER,val);
 else if ((!strcasecmp(tag,"exitmessage")) || (!strcasecmp(tag,"leavemessage")))
	addEvent(XPWANDTRIGGER_LEAVE,val);
 else if (!strcasecmp(tag,"button1message"))
	addEvent(XPWANDTRIGGER_BUTTON1,val);
 else if (!strcasecmp(tag,"button2message"))
	addEvent(XPWANDTRIGGER_BUTTON2,val);
 else if (!strcasecmp(tag,"button3message"))
	addEvent(XPWANDTRIGGER_BUTTON3,val);
 else if (!strcasecmp(tag,"button4message"))
	addEvent(XPWANDTRIGGER_BUTTON4,val);
 else
	xpTrigger::parseOption(tag,val);
}


void xpWandTrigger::reset(void)
{
 int i;
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevContains_ = 0;
 xpTrigger::reset();
}


void xpWandTrigger::switchOff(void)
{
 int i;
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevContains_ = 0;
 xpTrigger::switchOff();
}



void xpWandTrigger::checkEvents(pfTraverser *trav,int *occurred)
{
 int contains, i;
 pfVec3 wandpos;
 if (!volume_)
	{
	bzero(occurred,XPTRIGGER_MAXEVENTS*sizeof(int));
	return;
	}
 getLocalPosition(CAVE_WAND_NAV,trav,wandpos);
 contains = volume_->contains(wandpos);
 occurred[XPWANDTRIGGER_ENTER] = contains && (!prevContains_);
 occurred[XPWANDTRIGGER_LEAVE] = (!contains) && prevContains_;
 occurred[XPWANDTRIGGER_BUTTON1] = contains && (!prevButtonState_[0]) &&
				CAVEController->button[0];
 occurred[XPWANDTRIGGER_BUTTON2] = contains && (!prevButtonState_[1]) &&
				CAVEController->button[1];
 occurred[XPWANDTRIGGER_BUTTON3] = contains && (!prevButtonState_[2]) &&
				CAVEController->button[2];
 occurred[XPWANDTRIGGER_BUTTON4] = contains && (!prevButtonState_[3]) &&
				CAVEController->button[3];
 for (i=0; i < 4; i++)
	prevButtonState_[i] = CAVEController->button[i];
 prevContains_ = contains;
 if (xpDebug)
	{
	if (contains)
		setOutlineColor(1,0,0);
	else
		setOutlineColor(1,1,1);
	}
}
