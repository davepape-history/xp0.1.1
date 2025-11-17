#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <dpfSphere.h>
#include <pfcave.h>
#include "xpPointatTrigger.h"

pfType *xpPointatTrigger::classType_ = NULL; 

void xpPointatTrigger::init(void)
{
 if (classType_ == NULL)
	{
        xpTrigger::init();
        classType_ =  new pfType(xpTrigger::getClassType(), "xpPointatTrigger");
	}
}


xpPointatTrigger::xpPointatTrigger(void)
{
 int i;
 setType(classType_);  // set the Performer type of this instance
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevPointat_ = 0;
 distance_ = 10;
}



void xpPointatTrigger::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"startmessage"))
	addEvent(XPPOINTATTRIGGER_ENTER,val);
 else if (!strcasecmp(tag,"stopmessage"))
	addEvent(XPPOINTATTRIGGER_LEAVE,val);
 else if (!strcasecmp(tag,"button1message"))
	addEvent(XPPOINTATTRIGGER_BUTTON1,val);
 else if (!strcasecmp(tag,"button2message"))
	addEvent(XPPOINTATTRIGGER_BUTTON2,val);
 else if (!strcasecmp(tag,"button3message"))
	addEvent(XPPOINTATTRIGGER_BUTTON3,val);
 else if (!strcasecmp(tag,"button4message"))
	addEvent(XPPOINTATTRIGGER_BUTTON4,val);
 else if (!strcasecmp(tag,"distance"))
	distance_ = atof(val);
 else
	xpTrigger::parseOption(tag,val);
}


void xpPointatTrigger::reset(void)
{
 int i;
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevPointat_ = 0;
 xpTrigger::reset();
}


void xpPointatTrigger::switchOff(void)
{
 int i;
 for (i=0; i < 4; i++)
	prevButtonState_[i] = 0;
 prevPointat_ = 0;
 xpTrigger::switchOff();
}



void xpPointatTrigger::checkEvents(pfTraverser *trav,int *occurred)
{
 int pointat, i;
 pointat = testPoint(trav);
 occurred[XPPOINTATTRIGGER_ENTER] = pointat && (!prevPointat_);
 occurred[XPPOINTATTRIGGER_LEAVE] = (!pointat) && prevPointat_;
 occurred[XPPOINTATTRIGGER_BUTTON1] = pointat && (!prevButtonState_[0]) &&
				CAVEController->button[0];
 occurred[XPPOINTATTRIGGER_BUTTON2] = pointat && (!prevButtonState_[1]) &&
				CAVEController->button[1];
 occurred[XPPOINTATTRIGGER_BUTTON3] = pointat && (!prevButtonState_[2]) &&
				CAVEController->button[2];
 occurred[XPPOINTATTRIGGER_BUTTON4] = pointat && (!prevButtonState_[3]) &&
				CAVEController->button[3];
 for (i=0; i < 4; i++)
	prevButtonState_[i] = CAVEController->button[i];
 prevPointat_ = pointat;
}


int xpPointatTrigger::testPoint(pfTraverser *trav)
{
 pfVec3 wandpos,wanddir;
 pfMatrix mat,invmat;
 pfSegSet segset;
 pfHit **hits[32];
 CAVEGetPosition(CAVE_WAND_NAV,wandpos.vec);
 CAVEGetVector(CAVE_WAND_FRONT_NAV,wanddir.vec);
 trav->getMat(mat);
 invmat.invertAff(mat);
 wandpos.xformPt(wandpos,invmat);
 wanddir.xformVec(wanddir,invmat);
 segset.activeMask = 1;
 segset.isectMask = 0xFFFF;
 segset.discFunc = NULL;
 segset.bound = NULL;
 segset.mode = PFTRAV_IS_PRIM;
 segset.segs[0].pos = wandpos;
 segset.segs[0].dir = wanddir;
 segset.segs[0].length = distance_;
 return isect(&segset, hits);
}
