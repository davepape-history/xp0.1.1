#ifndef _xpNavigator_h_
#define _xpNavigator_h_

#include "xpGroup.h"
#include "xpPath.h"

class xpNavigator : public xpGroup
	{
	public:
	 xpNavigator(void);
	 virtual void reset(void);
	 virtual void setTransSpeed(float s);
	 virtual void setRotSpeed(float s);
	 virtual void teleportTo(pfVec3 pos);
	 virtual void setHeading(float h);
	 virtual void setHeadPosition(pfVec3 pos);
	 virtual void followPath(xpPath *path,float duration,float initTime=0);
	 virtual void followHeadPath(xpPath *path,float duration,float initTime=0);
	 virtual void setFlyMode(int flag=1);
	 virtual void setCollideMode(int flag=1);
	 virtual inline float transSpeed(void) { return transSpeed_; }
	 virtual inline float rotSpeed(void) { return rotSpeed_; }
	 virtual void attachTo(xpNode *node);
	 virtual void release(void);
	 virtual void setWandMode(int flag=1);
	private:
	 void pathNavigate(void);
	 void joystickNavigate(void);
	 void checkGround(void);
	 void checkCollision(void);
	 int positionOK(pfVec3 pos,pfHit **hits[32]);
	 void resetCollision(void);
	 void updateAttach(void);
	 float transSpeed_;
	 float rotSpeed_;
	 float prevTime_;
	 int flyMode_, prevFlyButton_;
	 int collideMode_, prevCollideButton_;
	 xpPath *path_;
	 float pathStartTime_, pathDuration_;
	 pfVec3 pathInitPos_;
	 float pathInitHeading_;
	 float pathInitTime_;
	 int headPath_;
	 pfVec3 prevCollidePos_;
	 pfVec3 position_;
	 float heading_;
	 xpNode *attachNode_;
	 pfMatrix attachNodePrevMatrix_;
	 int wandEnabled_;
	public:
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
