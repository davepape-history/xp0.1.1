#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <dpfSphere.h>
#include <pfcave.h>
#include "xpGlobals.h"
#include "xpUserTrigger.h"

pfType *xpUserTrigger::classType_ = NULL; 

void xpUserTrigger::init(void)
{
 if (classType_ == NULL)
	{
        xpTrigger::init();
        classType_ =  new pfType(xpTrigger::getClassType(), "xpUserTrigger");
	}
}


xpUserTrigger::xpUserTrigger(void)
{
 setType(classType_);  // set the Performer type of this instance
 prevContains_ = 0;
}



void xpUserTrigger::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"entermessage"))
	addEvent(XPUSERTRIGGER_ENTER,val);
 else if ((!strcasecmp(tag,"exitmessage")) || (!strcasecmp(tag,"leavemessage")))
	addEvent(XPUSERTRIGGER_LEAVE,val);
 else
	xpTrigger::parseOption(tag,val);
}


void xpUserTrigger::reset(void)
{
 prevContains_ = 0;
 xpTrigger::reset();
}


void xpUserTrigger::switchOff(void)
{
 prevContains_ = 0;
 xpTrigger::switchOff();
}



void xpUserTrigger::checkEvents(pfTraverser *trav,int *occurred)
{
 int contains;
 pfVec3 headpos;
 if (!volume_)
	{
	bzero(occurred,XPTRIGGER_MAXEVENTS*sizeof(int));
	return;
	}
 getLocalPosition(CAVE_HEAD_NAV,trav,headpos);
 contains = volume_->contains(headpos);
 occurred[XPUSERTRIGGER_ENTER] = contains && (!prevContains_);
 occurred[XPUSERTRIGGER_LEAVE] = (!contains) && prevContains_;
 prevContains_ = contains;
 if (xpDebug)
	{
	if (contains)
		setOutlineColor(1,0,0);
	else
		setOutlineColor(1,1,1);
	}
}
