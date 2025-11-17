#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pr/pfList.h>
#include <dpfSound.h>
#include "xpGlobals.h"
#include "xpWorld.h"
#include "xpSwitch.h"

pfType *xpSwitch::classType_ = NULL; 

void xpSwitch::init(void)
{
 if (classType_ == NULL)
	{
        pfSwitch::init();
        classType_ =  new pfType(pfSwitch::getClassType(), "xpSwitch");
	}
}


xpSwitch::xpSwitch(void) : xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
 newVal_ = initVal_ = PFSWITCH_ON;
}


void xpSwitch::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"initval"))
	{
	if (!strcasecmp(val,"on"))
		initVal_ = PFSWITCH_ON;
	else if (!strcasecmp(val,"off"))
		initVal_ = PFSWITCH_OFF;
	else
		initVal_ = atoi(val);
	}
 else
	xpNode::parseOption(tag,val);
}


void xpSwitch::postInit(pfGroup *root,pfList *nodeList)
{
 setVal(initVal_);
 newVal_ = initVal_;
 xpNode::postInit(root,nodeList);
}


void xpSwitch::message(char *message,xpNode *from)
{
 if (!strcmp(message,"on"))
	on();
 else if (!strcmp(message,"off"))
	off();
 else if (!strcmp(message,"toggle"))
	toggle();
 else if (!strncmp(message,"set ",4))
	{
	char childName[256];
	sscanf(message,"set %s",childName);
	selectChild(childName);
	}
 else
	xpNode::message(message,from);
}


void xpSwitch::reset(void)
{
 if (initVal_ != PFSWITCH_ON)
	turnOffChildren();
 setVal(initVal_);
 newVal_ = initVal_;
 xpNode::reset();
}


void xpSwitch::on(void)
{
 newVal_ = PFSWITCH_ON;
}


void xpSwitch::off(void)
{
 newVal_ = PFSWITCH_OFF;
}


void xpSwitch::toggle(void)
{
 if (getVal() == PFSWITCH_OFF)
	on();
 else
	off();
}


void xpSwitch::selectChild(char *name)
{
 int i;
 for (i=0; i < getNumChildren(); i++)
	if (!strcasecmp(name,getChild(i)->getName()))
		{
		newVal_ = i;
		break;
		}
}


int xpSwitch::app(pfTraverser *trav)
{
 if (newVal_ != getVal())
	{
	if (newVal_ != PFSWITCH_ON)
		turnOffChildren();
	setVal(newVal_);
	}
 return pfSwitch::app(trav);
}

int xpSwitch::needsApp(void)
{
 return TRUE;
}


void xpSwitch::turnOffChildren(void)
{
 int val = getVal();
 pfNode *node=NULL;
 if (val == PFSWITCH_ON)
	node = this;
 else if (val != PFSWITCH_OFF)
	node = getChild(val);
 if (node)
    {
    if (xpDebug)
	printf("Switch \"%s\": switching off node \"%s\"\n",getName(), node->getName());
    xpWorldPointer->switchOffTree(node);
    }
}
