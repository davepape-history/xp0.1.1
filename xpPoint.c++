#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <pfcave.h>
#include "xpPoint.h"

pfType *xpPoint::classType_ = NULL; 

void xpPoint::init(void)
{
 if (classType_ == NULL)
	{
        xpGroup::init();
        classType_ =  new pfType(xpGroup::getClassType(), "xpPoint");
	}
}


xpPoint::xpPoint(void)
{
 setType(classType_);  // set the Performer type of this instance
 pos_.set(0,0,0);
 worldPos_.set(0,0,0);
}


void xpPoint::parseOption(char *tag,char *val)
{
 if ((!strcasecmp(tag,"pos")) || (!strcasecmp(tag,"position")))
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&pos_[0],&pos_[1],&pos_[2]);
 else
	xpGroup::parseOption(tag,val);
}


void xpPoint::message(char *message,xpNode *from)
{
 if (!strcmp(message,"where"))
	{
	printf("%s is at %f %f %f\n",getName(),worldPos_[0],worldPos_[1],worldPos_[2]);
	}
 else
	xpGroup::message(message,from);
}


int xpPoint::app(pfTraverser *trav)
{
 pfMatrix xform;
 trav->getMat(xform);
 worldPos_.xformPt(pos_,xform);
 return xpGroup::app(trav);
}

int xpPoint::needsApp(void)
{
 return TRUE;
}




pfVec3 xpPoint::worldPosition(void)
{
 return worldPos_;
}


pfVec3 xpPoint::localPosition(pfTraverser *trav)
{
 pfMatrix xform, invXform;
 pfVec3 retval;
 trav->getMat(xform);
 invXform.invertAff(xform);
 retval.xformPt(worldPos_,invXform);
 return retval;
}
