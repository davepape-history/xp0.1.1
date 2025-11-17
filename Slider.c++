#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pr/pfList.h>
#include "Slider.h"

pfType *Slider::classType_ = NULL; 

void Slider::init(void)
{
 if (classType_ == NULL)
	{
        xpDCS::init();
        classType_ =  new pfType(xpDCS::getClassType(), "Slider");
	}
}


Slider::Slider(void)
{
 setType(classType_);  // set the Performer type of this instance
 startPos_.set(0,0,0);
 endPos_.set(0,0,0);
 active_ = 0;
}


void Slider::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"startpos"))
	sscanf(val,"%f%f%f",&startPos[0]_,&startPos[1]_,&startPos[2]_);
 else if (!strcasecmp(tag,"endpos"))
	sscanf(val,"%f%f%f",&endPos[0]_,&endPos[1]_,&endPos[2]_);
 else
	xpDCS::parseOption(tag,val);
}


void Slider::postInit(pfGroup *root,pfList *nodeList)
{
 setTrans(startPos_[0],startPos_[1],startPos_[2]);
 xpDCS::postInit(root,nodeList);
}


void Slider::message(char *msgstring,xpNode *from)
{
 if (!strcasecmp(msgstring,"start"))
	start();
 else
	xpDCS::message(msgstring,from);
}


void Slider::start(void)
{
 active_ = 1;
 startTime_ = pfGetTime();
}


void Slider::reset(void)
{
 active_ = 0;
 xpDCS::reset();
}


int Slider::app(pfTraverser *trav)
{
 if (active_)
	{
	float dt = pfGetTime() - startTime_;
	if (dt > 1.0f)
		{
		active_ = 0;
		setTrans(endPos_[0],endPos_[1],endPos_[2]);
		}
	else
		{
		pfVec3 pos = startPos_ + (endPos_ - startPos_) * dt;
		setTrans(pos[0],pos[1],pos[2]);
		}
	}
 return xpDCS::app(trav);
}

int Slider::needsApp(void)
{
 return TRUE;
}
