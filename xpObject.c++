#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pfdu.h>
#include <Performer/pf/pfGeode.h>
#include <Performer/pr/pfGeoSet.h>
#include <Performer/pr/pfGeoState.h>
#include <Performer/pf/pfChannel.h>
#include <Performer/pr/pfList.h>
#include <pfcave.h>
#include "xpGlobals.h"
#include "xpObject.h"

static void setTransparencyFlags(pfNode *node);
static pfNode * cacheLoadObject(char *file);


pfType *xpObject::classType_ = NULL; 

void xpObject::init(void)
{
 if (classType_ == NULL)
	{
        xpGroup::init();
        classType_ =  new pfType(xpGroup::getClassType(), "xpObject");
	xpGrabber::init();
	}
}


xpObject::xpObject(void)
{
 setType(classType_);  // set the Performer type of this instance
 isWall_ = 0;
 isFloor_ = 0;
 isGrab_ = 0;
 isDraw_ = 1;
 isTransparent_ = 0;
 isWireframe_ = 0;
 doCache_ = 1;
 grabber_ = NULL;
}


void xpObject::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"file"))
	{
	pfNode *obj;
#if 1
	if (doCache_)
		obj = cacheLoadObject(val);
	else
#endif
		obj = pfdLoadFile(val);
	if (obj)
		addChild(obj);
	}
 else if (!strcasecmp(tag,"wall"))
	sscanf(val,"%d",&isWall_);
 else if (!strcasecmp(tag,"floor"))
	sscanf(val,"%d",&isFloor_);
 else if (!strcasecmp(tag,"grab"))
	sscanf(val,"%d",&isGrab_);
 else if (!strcasecmp(tag,"draw"))
	sscanf(val,"%d",&isDraw_);
 else if ((!strcasecmp(tag,"transp")) || (!strcasecmp(tag,"transparent")))
	sscanf(val,"%d",&isTransparent_);
 else if ((!strcasecmp(tag,"wire")) || (!strcasecmp(tag,"wireframe")))
	sscanf(val,"%d",&isWireframe_);
 else if (!strcasecmp(tag,"cache"))
	sscanf(val,"%d",&doCache_);
 else
	xpGroup::parseOption(tag,val);
}


void xpObject::postInit(pfGroup *root,pfList *nodeList)
{
 uint isectMask=XP_ISECT_ALLMASK;
 if (isGrab_)
	{
	makeGrabDCS();
	grabber_->postInit(root,nodeList);
	}
 if (isWall_)
	isectMask |= XP_ISECT_WALLMASK;
 if (isFloor_)
	isectMask |= XP_ISECT_FLOORMASK;
 if (isGrab_)
	isectMask |= XP_ISECT_GRABMASK;
 setTravMask(PFTRAV_ISECT, isectMask, PFTRAV_SELF|PFTRAV_DESCEND|PFTRAV_IS_CACHE, PF_SET);
 if (!isDraw_)
	setTravMask(PFTRAV_DRAW, 0, PFTRAV_SELF|PFTRAV_DESCEND, PF_SET);
 if (isTransparent_)
	setTransparencyFlags(this);
 xpGroup::postInit(root,nodeList);
}

void xpObject::makeGrabDCS(void)
{
 grabber_ = new xpGrabber;
 while (getNumChildren())
	{
	pfNode *child = getChild(0);
	removeChild(child);
	grabber_->addChild(child);
	}
 grabber_->initBounds();
 addChild(grabber_);
}

static void setTransparencyFlags(pfNode *node)
{
 int i;
 if (node->isOfType(pfGeode::getClassType()))
	{
	pfGeode *geode = (pfGeode *)node;
	for (i=0; i < geode->getNumGSets(); i++)
		{
		pfGeoSet *gset = geode->getGSet(i);
		gset->getGState()->setMode(PFSTATE_TRANSPARENCY, PFTR_FAST);
		gset->setDrawBin(PFSORT_TRANSP_BIN);
		}
	}
 else if (node->isOfType(pfGroup::getClassType()))
	{
	pfGroup *group = (pfGroup *)node;
	for (i=0; i < group->getNumChildren(); i++)
		setTransparencyFlags(group->getChild(i));
	}
}


int xpObject::preDraw(pfTraverser *trav)
{
 if (isWireframe_)
	pfEnable(PFEN_WIREFRAME);
 return xpGroup::preDraw(trav);
}

int xpObject::needsPreDraw(void)
{
 return TRUE;
}

int xpObject::postDraw(pfTraverser *trav)
{
 if (isWireframe_)
	pfDisable(PFEN_WIREFRAME);
 return xpGroup::postDraw(trav);
}

int xpObject::needsPostDraw(void)
{
 return TRUE;
}


xpGrabber * xpObject::grabber(void)
{
 return grabber_;
}





struct _obj
	{
	char *file;
	pfNode *model;
	};

static pfList *objectCache = NULL;

static pfNode * cacheLoadObject(char *file)
{
 int i;
 struct _obj *entry;
 if (!objectCache)
	objectCache = new pfList(sizeof(struct _obj *),256);
 for (i=0; i < objectCache->getNum(); i++)
	{
	entry = (struct _obj *) objectCache->get(i);
	if (!strcmp(entry->file,file))
		return entry->model;
	}
 entry = (struct _obj *) pfMalloc(sizeof(struct _obj),pfGetSharedArena());
 entry->file = pfStrdup(file,pfGetSharedArena());
 entry->model = pfdLoadFile(file);
 objectCache->add(entry);
 return entry->model;
}
