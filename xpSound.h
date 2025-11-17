#ifndef _xpSound_h_
#define _xpSound_h_

#include <dpfVolume.h>
#include <Performer/pr/pfList.h>
#include <dpfLocalSound.h>
#include "xpNode.h"



class xpSound : public dpfLocalSound, public xpNode
	{
	public:
	 xpSound(dpfSoundServer *);
	 virtual void parseOption(char *tag,char *val);
	 virtual void message(char *message,xpNode *from);
	 virtual void switchOff(void);
	 virtual void reset(void);
	 virtual void fadeIn(float t);
	 virtual void fadeOut(float t);
	 virtual void stop(void);
	 virtual int	app(pfTraverser*);
	 virtual int	needsApp(void);
	protected:
	 virtual float computeAmplitude(pfVec3 userPos);
	private:
	 float fadeStartTime_, fadeStopTime_;
	 float fadeInTime_, fadeOutTime_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
