#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pfdu.h>
#include "xpTransform.h"

pfType *xpTransform::classType_ = NULL; 

void xpTransform::init(void)
{
 if (classType_ == NULL)
	{
        pfDCS::init();
        classType_ =  new pfType(pfDCS::getClassType(), "xpTransform");
	}
}


xpTransform::xpTransform(void) : xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
}


void xpTransform::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"translate"))
	{
	float x,y,z;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&x,&y,&z);
	setTrans(x,y,z);
	}
 else if (!strcasecmp(tag,"rotate"))
	{
	float h,p,r;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&p,&r,&h);
	setRot(h,p,r);
	}
 else if (!strcasecmp(tag,"scale"))
	{
	float s;
	sscanf(val,"%f",&s);
	setScale(s);
	}
 else
	xpNode::parseOption(tag,val);
}
