#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfTraverser.h>
#include <pfcave.h>
#include <dpfSphere.h>
#include <dpfBox.h>
#include "xpGlobals.h"
#include "xpSound.h"




pfType *xpSound::classType_ = NULL; 

void xpSound::init(void)
{
 if (classType_ == NULL)
	{
        dpfLocalSound::init();
        classType_ =  new pfType(dpfLocalSound::getClassType(), "xpSound");
	}
}



xpSound::xpSound(dpfSoundServer *server) : dpfLocalSound(server), xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
 fadeStartTime_ = -1;
 fadeStopTime_ = -1;
 fadeInTime_ = 0;
 fadeOutTime_ = 0;
 useNavPosition(1);
}


static void splitFileString(char *str,char *file,float *duration)
{
 char *p = strchr(str,',');
 if (p)
	*p = '\0';
 strcpy(file,str);
 if (p)
	*duration = atof(p+1);
}

void xpSound::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"file"))
	{
	char file[512];
	float duration=0;
	splitFileString(val,file,&duration);
	if (duration <= 0)
		fprintf(stderr,"WARNING: sound file \"%s\" needs duration value!\n",file);
	addFile(file,duration);
	setName(file);
	}
 else if (!strcasecmp(tag,"sphere"))
	{
	pfSphere sphere;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f%*[, \t]%f", &sphere.center[0], &sphere.center[1],
			&sphere.center[2], &sphere.radius);
	setVolume(new dpfSphere(sphere));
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
	}
 else if (!strcasecmp(tag,"maxdistance"))
	{
	setMaxDistance(atof(val));
	}
 else if (!strcasecmp(tag,"amplitude"))
	{
	setAmplitude(atof(val));
	}
 else if (!strcasecmp(tag,"loop"))
	{
	setLoop(atoi(val));
	}
 else
	xpNode::parseOption(tag,val);
}


void xpSound::message(char *message,xpNode *from)
{
 char fadecmd[256];
 sscanf(message,"%s",fadecmd);
 if (!strcmp(message,"play"))
	{
	if (xpDebug)
		printf("Sound \"%s\": playing\n",getName());
	play();
	}
 else if (!strcmp(message,"stop"))
	{
	if (xpDebug)
		printf("Sound \"%s\": stopping\n",getName());
	stop();
	}
 else if (!strcmp(fadecmd,"fadein"))
	{
	float t=1;
	sscanf(message,"%*s%f",&t);
	if (xpDebug)
		printf("Sound \"%s\": fading in; time=%f\n",getName(),t);
	fadeIn(t);
	}
 else if (!strcmp(fadecmd,"fadeout"))
	{
	float t=1;
	sscanf(message,"%*s%f",&t);
	if (xpDebug)
		printf("Sound \"%s\": fading out; time=%f\n",getName(),t);
	fadeOut(t);
	}
 else
	xpNode::message(message,from);
}


void xpSound::switchOff(void)
{
 stop();
 xpNode::switchOff();
}


void xpSound::reset(void)
{
 stop();
 xpNode::reset();
}


void xpSound::stop(void)
{
 fadeStartTime_ = -1;
 fadeStopTime_ = -1;
 fadeInTime_ = 0;
 fadeOutTime_ = 0;
 dpfLocalSound::stop();
}


void xpSound::fadeIn(float t)
{
 fadeStartTime_ = pfGetTime();
 fadeInTime_ = t;
 play();
}


void xpSound::fadeOut(float t)
{
 fadeStopTime_ = pfGetTime() + t;
 fadeOutTime_ = t;
}


int xpSound::app(pfTraverser *trav)
{
 if (isPlaying())
	{
	if ((fadeStopTime_ > 0) && (pfGetTime() > fadeStopTime_))
		stop();
	}
 return dpfLocalSound::app(trav);
}

int xpSound::needsApp(void)
{
 return TRUE;
}


float xpSound::computeAmplitude(pfVec3 userPos)
{
 float curTime = pfGetTime();
 float amp = dpfLocalSound::computeAmplitude(userPos);
 if (fadeStartTime_ > 0)
	{
	if ((curTime - fadeStartTime_ < fadeInTime_) && (fadeInTime_ > 0))
		amp *= (curTime - fadeStartTime_) / fadeInTime_;
	else
		fadeStartTime_ = -1;
	}
 if (fadeStopTime_ > 0)
	{
	if (fadeOutTime_ > 0)
		amp *= (fadeStopTime_ - curTime) / fadeOutTime_;
	}
 return amp;
}
