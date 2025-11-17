#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pr/pfList.h>
#include "xpWorld.h"
#include "xpGlobals.h"
#include "xpScene.h"


#define FADE_FRAMES	4


pfType *xpScene::classType_ = NULL; 

void xpScene::init(void)
{
 if (classType_ == NULL)
	{
        xpSwitch::init();
        classType_ =  new pfType(xpSwitch::getClassType(), "xpScene");
	}
}


xpScene::xpScene(void)
{
 setType(classType_);  // set the Performer type of this instance
 fadeInFrame_ = 0;
 fadeOutFrame_ = 0;
}


void xpScene::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"file"))
	xpWorldPointer->parseFile(val,this);
 else
	xpSwitch::parseOption(tag,val);
}


void xpScene::fadeIn(void)
{
 if (getVal() != PFSWITCH_ON)
	{
	fadeInFrame_ = FADE_FRAMES;
	fadeOutFrame_ = 0;
	on();
	}
}

void xpScene::fadeOut(void)
{
 if (getVal() != PFSWITCH_OFF)
	{
	fadeInFrame_ = 0;
	fadeOutFrame_ = FADE_FRAMES;
	}
}


int xpScene::app(pfTraverser *trav)
{
 if (fadeInFrame_ > 0)
	{
	fadeInFrame_--;
	}
 if (fadeOutFrame_ > 0)
	{
	fadeOutFrame_--;
	if (!fadeOutFrame_)
		off();
	}
 return xpSwitch::app(trav);
}

int xpScene::needsApp(void)
{
 return TRUE;
}


int xpScene::preDraw(pfTraverser *trav)
{
 if (fadeInFrame_ > 0)
	{
	glEnable(GL_SAMPLE_MASK_SGIS);
	glSampleMaskSGIS(((float)fadeInFrame_)/FADE_FRAMES,GL_TRUE);
	}
 else if (fadeOutFrame_ > 0)
	{
	glEnable(GL_SAMPLE_MASK_SGIS);
	glSampleMaskSGIS(((float)fadeOutFrame_)/FADE_FRAMES,GL_FALSE);
	}
 return xpSwitch::preDraw(trav);
}

int xpScene::needsPreDraw(void)
{
 return TRUE;
}

int xpScene::postDraw(pfTraverser *trav)
{
 glDisable(GL_SAMPLE_MASK_SGIS);
 return xpSwitch::postDraw(trav);
}

int xpScene::needsPostDraw(void)
{
 return TRUE;
}
