#ifndef _xpTrigger_h_
#define _xpTrigger_h_

#include <dpfVolume.h>
#include <Performer/pr/pfList.h>
#include <Performer/pr/pfGeoSet.h>
#include "xpGroup.h"


#define XPTRIGGER_MAXEVENTS	32

struct xpTriggerEvent
	{
	int type;		/* Event ID - in the range 0 to XPTRIGGER_MAXEVENTS-1 */
	char *recipientName;
	xpNode *recipient;
	char *message;
	float delay;
	};


class xpTrigger : public xpGroup
	{
	public:
	 xpTrigger(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual void message(char *msgstring,xpNode *from);
	 virtual void reset(void);
	 virtual void switchOff(void);
	 void setVolume(dpfVolume *vol);
	 void addEvent(int eventID,xpNode *recipient,char *message);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	protected:
	 void addEvent(int eventID,char *recipientMessage);
	 virtual void checkEvents(pfTraverser *trav,int *occurred)=0;
	 dpfVolume *volume_;
	 int volumeType_;
	 pfGeoSet * volumeOutline_;
	 void makeOutline(void);
	 void setOutlineColor(float r,float g,float b);
	private:
	 pfList *eventList_;
	 pfList *messageList_;
	 int enabled_, initState_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
