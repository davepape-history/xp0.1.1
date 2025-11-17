#ifndef _xpDCS_h_
#define _xpDCS_h_

#include <Performer/pr/pfLinMath.h>
#include <Performer/pf/pfDCS.h>
#include "xpNode.h"


typedef struct
	{
	pfVec3 pos;
	pfQuat quat;
	} xpPosQuat;


class xpDCS : public pfDCS, public xpNode
	{
	public:
	 xpDCS(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual void message(char *msgstring,xpNode *from);
	 virtual void reset(void);
	 virtual void setPosQuat(xpPosQuat);
	 virtual void interpPosQuat(float,xpPosQuat,xpPosQuat);
	 virtual void changeCoordSystem(pfNode *);
	 virtual xpPosQuat posQuat(void);
	private:
	 pfMatrix initMat_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
