#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include "xpWorld.h"
#include "xpGrabber.h"


static pfBox getGroupBoundingBox(pfGroup *group);
static pfBox getBoundingBox(pfNode *node);


pfType *xpGrabber::classType_ = NULL; 

void xpGrabber::init(void)
{
 if (classType_ == NULL)
	{
        xpDCS::init();
        classType_ =  new pfType(xpDCS::getClassType(), "xpGrabber");
        xpHighlight::init();
	}
}


xpGrabber::xpGrabber(void)
{
 setType(classType_);  // set the Performer type of this instance
 grabbable_ = 1;
 prevButton_ = 0;
 grabbed_ = 0;
 grabMat_.makeIdent();
 setMatType(PFMAT_TRANS|PFMAT_ROT);
 highlightSwitch_ = new pfSwitch;
 highlightSwitch_->setVal(PFSWITCH_OFF);
 highlightType_ = XPGRAB_BOX_HIGHLIGHT;
 highlightBox_ = NULL;
 highlightObject_ = NULL;
 addChild(highlightSwitch_);
 dynamicBounds_ = 0;
 highlighted_ = 0;
}


void xpGrabber::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"dynamic"))
	{
	setDynamicBounds(atoi(val));
	}
 else if (!strcasecmp(tag,"highlight"))
	getHighlightType(val);
 else
	xpDCS::parseOption(tag,val);
}


void xpGrabber::getHighlightType(char *val)
{
 if (!strcasecmp(val,"box"))
	highlightType_ = XPGRAB_BOX_HIGHLIGHT;
 else if (!strcasecmp(val,"none"))
	highlightType_ = XPGRAB_NO_HIGHLIGHT;
 else
	{
	highlightType_ = XPGRAB_OBJECT_HIGHLIGHT;
	highlightObject_ = pfStrdup(val);
	}
}


void xpGrabber::postInit(pfGroup *root,pfList *nodeList)
{
 if (highlightType_ == XPGRAB_BOX_HIGHLIGHT)
	{
	highlightBox_ = new xpHighlight;
	highlightSwitch_->addChild(highlightBox_);
	}
 else if (highlightType_ == XPGRAB_OBJECT_HIGHLIGHT)
	{
	pfNode *obj = (xpWorld::findNodeByName(highlightObject_,nodeList))->pfnode();
	obj->getParent(0)->removeChild(obj);
	highlightSwitch_->addChild(obj);
	}
 initBounds();
 xpDCS::postInit(root,nodeList);
}


void xpGrabber::setHighlight(int type,pfNode *obj)
{
 highlightType_ = type;
 if ((highlightType_ == XPGRAB_BOX_HIGHLIGHT) && (!highlightBox_))
	{
	highlightBox_ = new xpHighlight;
	highlightSwitch_->addChild(highlightBox_);
	}
 else if (highlightType_ == XPGRAB_OBJECT_HIGHLIGHT)
	{
	highlightSwitch_->addChild(obj);
	}
 else if (highlightType_ == XPGRAB_NO_HIGHLIGHT)
	{
	while (highlightSwitch_->getNumChildren())
		highlightSwitch_->removeChild(highlightSwitch_->getChild(0));
	}
 initBounds();
}


void xpGrabber::reset(void)
{
 grabbed_ = 0;
 prevButton_ = 0;
 highlightSwitch_->setVal(PFSWITCH_OFF);
 xpDCS::reset();
}


void xpGrabber::switchOff(void)
{
 grabbed_ = 0;
 prevButton_ = 0;
 xpDCS::switchOff();
}


void xpGrabber::setDynamicBounds(int val)
{
 dynamicBounds_ = val;
}

void xpGrabber::setGrabbable(int v)
{
 grabbable_ = v;
 if ((!grabbable_) && (grabbed_))
	release();
 if (!grabbable_)
	highlightSwitch_->setVal(PFSWITCH_OFF);
}

void xpGrabber::initBounds(void)
{
 boundbox_ = getGroupBoundingBox(this);
 if (highlightBox_)
	highlightBox_->setBox(&boundbox_);
}


int xpGrabber::isGrabbed(void)
{
 return grabbed_;
}

int xpGrabber::isHighlighted(void)
{
 return highlighted_;
}


void xpGrabber::grab(pfTraverser *trav)
{
 if (!grabbed_)
	{
	pfMatrix invmat;
	getInverseWandMatrix(trav,invmat);
	getMat(grabMat_);
	grabMat_ *= invmat;
	grabbed_ = 1;
	}
}


void xpGrabber::release(void)
{
 grabbed_ = 0;
}


void xpGrabber::getWandPosition(pfTraverser *trav,pfVec3 & vec)
{
 pfMatrix mat,travmat,invmat;
 pfVec3 pos;
 CAVEGetPosition(CAVE_WAND_NAV, pos.vec);
 getMat(mat);
 trav->getMat(travmat);
 mat *= travmat;
 invmat.invertAff(mat);
 vec.xformPt(pos,invmat);
}


void xpGrabber::getWandSeg(pfTraverser *trav,pfSeg & seg)
{
 pfMatrix mat,travmat,invmat;
 pfVec3 pos0,pos1, end0,end1;
 CAVEGetPosition(CAVE_WAND_NAV, pos0.vec);
 CAVEGetVector(CAVE_WAND_FRONT_NAV, pos1.vec);
 pos1 += pos0;
 getMat(mat);
 trav->getMat(travmat);
 mat *= travmat;
 invmat.invertAff(mat);
 end0.xformPt(pos0,invmat);
 end1.xformPt(pos1,invmat);
 seg.makePts(end0,end1);
}


int xpGrabber::app(pfTraverser *trav)
{
 if (dynamicBounds_)
	initBounds();
 if (grabbed_)
	{
	if ((CAVEBUTTON2) && (!prevButton_))
		release();
	}
 else if (grabbable_)
	{
	pfSeg wandSeg;
	getWandSeg(trav, wandSeg);
	if (boundbox_.isect(&wandSeg,NULL,NULL))
		{
		highlightSwitch_->setVal(PFSWITCH_ON);
		highlighted_ = 1;
		if ((CAVEBUTTON2) && (!prevButton_))
			grab(trav);
		}
	else
		{
		highlightSwitch_->setVal(PFSWITCH_OFF);
		highlighted_ = 0;
		}
	}
 prevButton_ = CAVEBUTTON2;
 if (grabbed_)
	{
	pfMatrix sensMat, newMat;
	getWandMatrix(trav,sensMat);
	newMat = grabMat_ * sensMat;
	setMat(newMat);
	}
 return xpDCS::app(trav);
}

int xpGrabber::needsApp(void)
{
 return TRUE;
}

void xpGrabber::getWandMatrix(pfTraverser *trav,pfMatrix& m)
{
 pfMatrix wandMat,travMat,invTravMat;
 float or[3],pos[3];
 CAVEGetPosition(CAVE_WAND_NAV,pos); 
 CAVEGetOrientation(CAVE_WAND_NAV,or);
 wandMat.makeTrans(pos[0],pos[1],pos[2]);
 wandMat.preRot(or[2],0.0,0.0,1.0,wandMat);
 wandMat.preRot(or[0],1.0,0.0,0.0,wandMat);
 wandMat.preRot(or[1],0.0,1.0,0.0,wandMat);
 trav->getMat(travMat);
 invTravMat.invertAff(travMat);
 m = wandMat * invTravMat;
}


void xpGrabber::getInverseWandMatrix(pfTraverser *trav,pfMatrix& m)
{
 pfMatrix invWandMat,travMat;
 float or[3],pos[3];
 CAVEGetPosition(CAVE_WAND_NAV,pos); 
 CAVEGetOrientation(CAVE_WAND_NAV,or);
 invWandMat.makeRot(-or[1],0.0,1.0,0.0);
 invWandMat.preRot(-or[0],1.0,0.0,0.0,invWandMat);
 invWandMat.preRot(-or[2],0.0,0.0,1.0,invWandMat);
 invWandMat.preTrans(-pos[0],-pos[1],-pos[2],invWandMat);
 trav->getMat(travMat);
 m = travMat * invWandMat;
}


/*****************/
#include <Performer/pf/pfSCS.h>
#include <Performer/pf/pfGeode.h>
#include <Performer/pr/pfGeoSet.h>

static pfBox getGroupBoundingBox(pfGroup *group)
{
 pfBox box,cbox;
 int i;
 box.makeEmpty();
 for (i=0; i < group->getNumChildren(); i++)
	{
	cbox = getBoundingBox(group->getChild(i));
	box.extendBy(&cbox);
	}
 return box;
}

static pfBox getBoundingBox(pfNode *node)
{
 pfBox box;
 box.makeEmpty();
 if (node->isOfType(pfGeode::getClassType()))
	{
	pfGeode *geode = (pfGeode *)node;
	int i;
	pfBox gbox;
	for (i=0; i < geode->getNumGSets(); i++)
		{
		geode->getGSet(i)->getBound(&gbox);
		box.extendBy(&gbox);
		}
	}
 else if (node->isOfType(pfSCS::getClassType()))
	{
	pfMatrix mat;
	box = getGroupBoundingBox((pfGroup *)node);
	((pfSCS *)node)->getMat(mat);
	box.xform(&box,mat);
	}
 else if (node->isOfType(pfGroup::getClassType()))
	box = getGroupBoundingBox((pfGroup *)node);
 return box;
}
/*****************/
