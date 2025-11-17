#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pf/pfGeode.h>
#include <Performer/pfdu.h>
#include <dpfSphere.h>
#include <dpfBox.h>
#include <pfcave.h>
#include "xpWorld.h"
#include "xpTrigger.h"
#include "xpGlobals.h"

#define NO_VOLUME	0
#define SPHERE_VOLUME	1
#define BOX_VOLUME	2



struct _delayedMessage
	{
	struct xpTriggerEvent *event;
	float sendTime;
	};



pfType *xpTrigger::classType_ = NULL; 

void xpTrigger::init(void)
{
 if (classType_ == NULL)
	{
	xpGroup::init();
	classType_ =  new pfType(xpGroup::getClassType(), "xpTrigger");
	}
}




xpTrigger::xpTrigger(void)
{
 setType(classType_);  // set the Performer type of this instance
 volume_ = NULL;
 volumeType_ = NO_VOLUME;
 eventList_ = new pfList(sizeof(xpTriggerEvent *), 4);
 messageList_ = new pfList;
 volumeOutline_ = NULL;
 enabled_ = initState_ = 1;
}

void xpTrigger::setVolume(dpfVolume *vol)
{
 volume_ = vol;
}

void xpTrigger::addEvent(int eventID,xpNode *recipient,char *message)
{
 xpTriggerEvent *event;
 event = (xpTriggerEvent *) pfMalloc(sizeof(xpTriggerEvent),pfGetSharedArena());
 event->type = eventID;
 event->recipient = recipient;
 event->recipientName = (char *) recipient->pfnode()->getName();
 event->message = pfStrdup(message,pfGetSharedArena());
 eventList_->add(event);
}

static void splitEventString(char *str,char *recipient,char *message,float *delay)
{
 char *p1 = strchr(str,','), *p2;
 if (p1)
	{
	*p1 = '\0';
	p1++;
	while ((*p1==' ') || (*p1=='\t'))
		p1++;
	p2 = strchr(p1,',');
	if (p2)
		{
		*p2 = '\0';
		p2++;
		while ((*p2==' ') || (*p2=='\t'))
			p2++;
		*delay = atof(p2);
		}
	else
		*delay = 0;
	strcpy(message,p1);
	}
 strcpy(recipient,str);
}

void xpTrigger::addEvent(int eventID,char *recipientMessage)
{
 char recipientName[512],message[512];
 float delay;
 xpTriggerEvent *event;
 splitEventString(recipientMessage,recipientName,message,&delay);
 event = (xpTriggerEvent *) pfMalloc(sizeof(xpTriggerEvent),pfGetSharedArena());
 event->type = eventID;
 event->recipient = NULL;
 event->recipientName = pfStrdup(recipientName,pfGetSharedArena());
 event->message = pfStrdup(message,pfGetSharedArena());
 event->delay = delay;
 eventList_->add(event);
}


void xpTrigger::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"sphere"))
	{
	pfSphere sphere;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f%*[, \t]%f", &sphere.center[0], &sphere.center[1],
			&sphere.center[2], &sphere.radius);
	setVolume(new dpfSphere(sphere));
	volumeType_ = SPHERE_VOLUME;
	}
 else if (!strcasecmp(tag,"box"))
	{
	pfBox box;
	pfVec3 min,max;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f%*[, \t]%f%*[, \t]%f%*[, \t]%f", &min[0], &min[1], &min[2],
			&max[0], &max[1], &max[2]);
	box.min = min;
	box.max = max;
	setVolume(new dpfBox(box));
	volumeType_ = BOX_VOLUME;
	}
 else if (!strcasecmp(tag,"initstate"))
	{
	if (!strcasecmp(val,"off"))
		initState_ = 0;
	else
		initState_ = 1;
	}
 else
	xpGroup::parseOption(tag,val);
}


void xpTrigger::postInit(pfGroup *root,pfList *nodeList)
{
 int i;
 for (i=0; i < eventList_->getNum(); i++)
	{
	xpTriggerEvent *event = (xpTriggerEvent *) eventList_->get(i);
	if (!event->recipient)
		{
		event->recipient = xpWorld::findNodeByName(event->recipientName,nodeList);
		if (!event->recipient)
			fprintf(stderr,"WARNING: Trigger \"%s\" couldn't find message"
				" recipient \"%s\"\n",getName(),event->recipientName);
		}
	}
 enabled_ = initState_;
 if (xpDebug)
	makeOutline();
 xpGroup::postInit(root,nodeList);
}


void xpTrigger::message(char *msgstring,xpNode *from)
{
 if (!strcmp(msgstring,"enable"))
	enabled_ = 1;
 else if (!strcmp(msgstring,"disable"))
	enabled_ = 0;
 else
	xpGroup::message(msgstring,from);
}


void xpTrigger::reset(void)
{
 while (messageList_->getNum())
	{
	struct _delayedMessage *msg = (struct _delayedMessage *)messageList_->get(0);
	pfFree(msg);
	messageList_->removeIndex(0);
	}
 enabled_ = initState_;
 xpGroup::reset();
}


void xpTrigger::switchOff(void)
{
 while (messageList_->getNum())
	{
	struct _delayedMessage *msg = (struct _delayedMessage *)messageList_->get(0);
	pfFree(msg);
	messageList_->removeIndex(0);
	}
 xpGroup::switchOff();
}


int xpTrigger::app(pfTraverser *trav)
{
 float time = pfGetTime();
 int i;
 if (enabled_)
	{
	int occurred[XPTRIGGER_MAXEVENTS];
	checkEvents(trav,occurred);
	for (i=0; i < eventList_->getNum(); i++)
		{
		xpTriggerEvent *event = (xpTriggerEvent *) eventList_->get(i);
		if (occurred[event->type])
			{
			if (event->recipient)
				{
				struct _delayedMessage *msg =  (struct _delayedMessage *) pfMalloc(sizeof(struct _delayedMessage));
				msg->event = event;
				msg->sendTime = time + event->delay;
				messageList_->add(msg);
				}
			}
		}
	}
 else
	{
	if (xpDebug)
		setOutlineColor(0,0,1);
	}
 for (i=messageList_->getNum()-1; i>=0 ; i--)
	{
	struct _delayedMessage *msg = (struct _delayedMessage *)messageList_->get(i);
	if (msg->sendTime <= time)
		{
		if (xpDebug)
			printf("Trigger \"%s\":  sending \"%s\" to node \"%s\"\n",
					getName(), msg->event->message,
					msg->event->recipient->pfnode()->getName());
		msg->event->recipient->message(msg->event->message,this);
		pfFree(msg);
		messageList_->removeIndex(i);
		}
	}
 return xpGroup::app(trav);
}

int xpTrigger::needsApp(void)
{
 return TRUE;
}



static pfGeoSet * makeBox(pfBox * box);
static pfGeoSet * makeSphere(pfSphere * sphere);

void xpTrigger::makeOutline(void)
{
 if (volumeType_ == BOX_VOLUME)
	volumeOutline_ = makeBox((dpfBox *)volume_);
 else if (volumeType_ == SPHERE_VOLUME)
	volumeOutline_ = makeSphere((dpfSphere *)volume_);
 if (volumeOutline_)
	{
	pfGeode *geode = new pfGeode;
	geode->addGSet(volumeOutline_);
	geode->setTravMask(PFTRAV_ISECT, 0, PFTRAV_SELF|PFTRAV_DESCEND, PF_SET);
	addChild(geode);
	}
}


void xpTrigger::setOutlineColor(float r,float g,float b)
{
 if (volumeOutline_)
	{
	pfVec4 *colors;
	ushort *ilist;
	volumeOutline_->getAttrLists(PFGS_COLOR4,(void **)&colors,&ilist);
	colors[0][0] = r;
	colors[0][1] = g;
	colors[0][2] = b;
	volumeOutline_->setAttr(PFGS_COLOR4,PFGS_OVERALL,colors,ilist);
	}
}


static pfGeoSet * makeBox(pfBox * box)
{
 pfGeoSet *gset = new pfGeoSet;
 pfVec3 * verts = (pfVec3 *) pfMalloc(8 * sizeof(pfVec3),pfGetSharedArena());
 int *lengths = (int *) pfMalloc(8 * sizeof(int),pfGetSharedArena());
 ushort *ilist_v = (ushort *) pfMalloc(24 * sizeof(ushort),pfGetSharedArena());
 pfVec4 *color = (pfVec4 *) pfMalloc(sizeof(pfVec4),pfGetSharedArena());
 ushort *ilist_c = (ushort *) pfMalloc(1 * sizeof(ushort),pfGetSharedArena());
 gset->setPrimType(PFGS_LINESTRIPS);
 gset->setNumPrims(8);
 lengths[0] = 10;
 lengths[1] = 2;
 lengths[2] = 2;
 lengths[3] = 2;
 lengths[4] = 2;
 lengths[5] = 2;
 lengths[6] = 2;
 lengths[7] = 2;
 gset->setPrimLengths(lengths);
 verts[0] = box->min;
 verts[1][0] = box->max[0];  verts[1][1] = box->min[1];  verts[1][2] = box->min[2];
 verts[2][0] = box->max[0];  verts[2][1] = box->max[1];  verts[2][2] = box->min[2];
 verts[3][0] = box->min[0];  verts[3][1] = box->max[1];  verts[3][2] = box->min[2];
 verts[4][0] = box->min[0];  verts[4][1] = box->min[1];  verts[4][2] = box->max[2];
 verts[5][0] = box->max[0];  verts[5][1] = box->min[1];  verts[5][2] = box->max[2];
 verts[6] = box->max;
 verts[7][0] = box->min[0];  verts[7][1] = box->max[1];  verts[7][2] = box->max[2];
 ilist_v[0] = 0;   ilist_v[1] = 1;   ilist_v[2] = 2;   ilist_v[3] = 3;   ilist_v[4] = 0;
   ilist_v[5] = 4;   ilist_v[6] = 5;   ilist_v[7] = 6;   ilist_v[8] = 7;   ilist_v[9] = 4;
 ilist_v[10] = 1;   ilist_v[11] = 5;
 ilist_v[12] = 2;   ilist_v[13] = 6;
 ilist_v[14] = 3;   ilist_v[15] = 7;
 ilist_v[16] = 4;   ilist_v[17] = 1;
 ilist_v[18] = 5;   ilist_v[19] = 2;
 ilist_v[20] = 6;   ilist_v[21] = 3;
 ilist_v[22] = 7;   ilist_v[23] = 0;
 gset->setAttr(PFGS_COORD3, PFGS_PER_VERTEX, verts, ilist_v);
 color->set(1,1,1,1);
 ilist_c[0] = 0;
 gset->setAttr(PFGS_COLOR4, PFGS_OVERALL, color, ilist_c);
 gset->setLineWidth(1.0);
 gset->setGState(new pfGeoState);
 return gset;
}

static pfGeoSet * makeSphere(pfSphere * sphere)
{
 pfGeoSet *gset;
 pfVec4 *colorAttr;
 pfMatrix matrix;
 gset = pfdNewSphere(32,pfGetSharedArena());
 colorAttr = (pfVec4 *) pfMalloc(sizeof(pfVec4),pfGetSharedArena());
 colorAttr->set(1,1,1,1);
 gset->setAttr(PFGS_COLOR4,PFGS_OVERALL,colorAttr,NULL);
 gset->setLineWidth(1.0);
 gset->setGState(new pfGeoState);
 gset->setDrawMode(PFEN_WIREFRAME,1);
 gset->getGState()->setMode(PFSTATE_ENWIREFRAME,1);
 matrix.makeScale(sphere->radius,sphere->radius,sphere->radius);
 matrix.postTrans(matrix,sphere->center[0],sphere->center[1],sphere->center[2]);
 pfdXformGSet(gset,matrix);
 return gset;
}
