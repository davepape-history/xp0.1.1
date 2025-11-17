#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfLightSource.h>
#include <Performer/pfdu.h>
#include "xpLight.h"

pfType *xpLight::classType_ = NULL; 

void xpLight::init(void)
{
 if (classType_ == NULL)
	{
        pfLightSource::init();
        classType_ =  new pfType(pfLightSource::getClassType(), "xpLight");
	}
}


xpLight::xpLight(void) : xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
 x_ = 0;
 y_ = 0;
 z_ = 1;
 w_ = 0;
 colorR_ = 1;
 colorG_ = 1;
 colorB_ = 1;
}


void xpLight::parseOption(char *tag,char *val)
{
 if ((!strcasecmp(tag,"pos")) || (!strcasecmp(tag,"position")))
	{
	x_ = y_ = z_ = w_ = 0;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f%*[, \t]%f",&x_,&y_,&z_,&w_);
	setPos(x_,y_,z_,w_);
	}
 else if (!strcasecmp(tag,"color"))
	{
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&colorR_,&colorG_,&colorB_);
	setColor(PFLT_DIFFUSE, colorR_, colorG_, colorB_);
	}
 else
	xpNode::parseOption(tag,val);
}


void xpLight::message(char *msgstring,xpNode *from)
{
 if (!strcmp(msgstring,"on"))
	on();
 else if (!strcmp(msgstring,"off"))
	off();
 else if (!strcmp(msgstring,"toggle"))
	{
	if (isOn())
		off();
	else
		on();
	}
 else
	xpNode::message(msgstring,from);
}
