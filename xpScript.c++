#include <Performer/pr/pfFog.h>
#include <Performer/pf/pfEarthSky.h>
#include "xpScene.h"
#include "xpPath.h"
#include "xpNavigator.h"
#include "xpGlobals.h"
#include "xpScript.h"

/*------------------------ Script Command class -------------------------*/

/*  This is a single command (e.g. "NavSpeed 10") within a ScriptCue     */

class ScriptCommand
	{
	public:
	 ScriptCommand(char *text,xpWorld *world);
	 void execute(void);
	private:
	 xpWorld *world_;
	 typedef enum { SCR_SCENE_ON, SCR_SCENE_OFF, SCR_NAV_SPEED,
			SCR_SKY, SCR_CLIP, SCR_CULL, SCR_TELEPORT,
			SCR_FOLLOW_PATH, SCR_FADE_IN, SCR_FADE_OUT,
			SCR_FOG, SCR_FOG_OFF, SCR_RESET_SCENE,
			SCR_RESET_WORLD, SCR_FLY, SCR_COLLIDE,
			SCR_HEAD_PATH, SCR_ATTACH_NAV, SCR_RELEASE_NAV,
			SCR_CALL } CommandType;
	 CommandType type_;
	 xpScene * scene_;
	 float	navSpeed_;
	 pfVec3	skyColor_;
	 pfVec2	clipDistance_;
	 int	cullFlag_;
	 xpPath * path_;
	 float	pathTime_,pathInitTime_;
	 pfVec3	teleportPos_;
	 float teleportHeading_;
	 int teleportSetHeading_;
	 pfFog *fog_;
	 int flag_;
	 xpNode * node_;
	 char *callCommand_;
	};

ScriptCommand::ScriptCommand(char *text,xpWorld *world)
{
 char typeName[512];
 world_ = world;
 scene_ = NULL;
 navSpeed_ = 1;
 clipDistance_[0] = CAVENear;
 clipDistance_[1] = CAVEFar;
 path_ = NULL;
 pathTime_ = 10;
 pathInitTime_ = 0;
 sscanf(text,"%s",typeName);
 if (!strcasecmp(typeName,"sceneon"))
	{
	char sceneName[512];
	type_ = SCR_SCENE_ON;
	sscanf(text,"%*s%s",sceneName);
	scene_ = (xpScene *) world->find(sceneName,xpScene::getClassType());
	if ((!scene_) && (xpDebug))
		fprintf(stderr,"ERROR: Script could not find scene \"%s\"\n",sceneName);
	}
 else if (!strcasecmp(typeName,"sceneoff"))
	{
	char sceneName[512];
	type_ = SCR_SCENE_OFF;
	sscanf(text,"%*s%s",sceneName);
	scene_ = (xpScene *) world->find(sceneName,xpScene::getClassType());
	if ((!scene_) && (xpDebug))
		fprintf(stderr,"ERROR: Script could not find scene \"%s\"\n",sceneName);
	}
 else if (!strcasecmp(typeName,"fadein"))
	{
	char sceneName[512];
	type_ = SCR_FADE_IN;
	sscanf(text,"%*s%s",sceneName);
	scene_ = (xpScene *) world->find(sceneName,xpScene::getClassType());
	if ((!scene_) && (xpDebug))
		fprintf(stderr,"ERROR: Script could not find scene \"%s\"\n",sceneName);
	}
 else if (!strcasecmp(typeName,"fadeout"))
	{
	char sceneName[512];
	type_ = SCR_FADE_OUT;
	sscanf(text,"%*s%s",sceneName);
	scene_ = (xpScene *) world->find(sceneName,xpScene::getClassType());
	if ((!scene_) && (xpDebug))
		fprintf(stderr,"ERROR: Script could not find scene \"%s\"\n",sceneName);
	}
 else if (!strcasecmp(typeName,"navspeed"))
	{
	type_ = SCR_NAV_SPEED;
	sscanf(text,"%*s%f",&navSpeed_);
	}
 else if (!strcasecmp(typeName,"sky"))
	{
	type_ = SCR_SKY;
	sscanf(text,"%*s%f%f%f",&skyColor_[0],&skyColor_[1],&skyColor_[2]);
	}
 else if (!strcasecmp(typeName,"clip"))
	{
	type_ = SCR_CLIP;
	sscanf(text,"%*s%f%f",&clipDistance_[0],&clipDistance_[1]);
	}
 else if (!strcasecmp(typeName,"cull"))
	{
	char valstr[512];
	sscanf(text,"%*s%s",valstr);
	type_ = SCR_CULL;
	if (!strcasecmp(valstr,"off"))
		cullFlag_ = 0;
	else if (!strcasecmp(valstr,"on"))
		cullFlag_ = 1;
	else
		sscanf(text,"%*s%d",&cullFlag_);
	}
 else if (!strcasecmp(typeName,"teleport"))
	{
	type_ = SCR_TELEPORT;
	if (sscanf(text,"%*s%f%f%f%f",&teleportPos_[0],&teleportPos_[1],&teleportPos_[2],
			&teleportHeading_) > 3)
		teleportSetHeading_ = 1;
	else
		teleportSetHeading_ = 0;
	}
 else if (!strcasecmp(typeName,"followpath"))
	{
	char filename[512];
	type_ = SCR_FOLLOW_PATH;
	if (sscanf(text,"%*s%s%f%f",filename,&pathTime_,&pathInitTime_) > 0)
		{
		path_ = new xpPath;
		path_->readFile(filename);
		}
	}
 else if (!strcasecmp(typeName,"followheadpath"))
	{
	char filename[512];
	type_ = SCR_HEAD_PATH;
	if (sscanf(text,"%*s%s%f%f",filename,&pathTime_,&pathInitTime_) > 0)
		{
		path_ = new xpPath;
		path_->readFile(filename);
		}
	}
 else if (!strcasecmp(typeName,"fog"))
	{
	char offstr[512];
	sscanf(text,"%*s%s",offstr);
	if (!strcasecmp(offstr,"off"))
		type_ = SCR_FOG_OFF;
	else
		{
		float fogR, fogG, fogB;
		float onset, opaque;
		type_ = SCR_FOG;
		sscanf(text,"%*s%f%f%f%f%f",&fogR,&fogG,&fogB,&onset,&opaque);
		fog_ = new pfFog;
		fog_->setColor(fogR,fogG,fogB);
		fog_->setFogType(PFFOG_PIX_LIN);
		fog_->setRange(onset,opaque);
		}
	}
 else if (!strcasecmp(typeName,"reset"))
	{
	char sceneName[512];
	type_ = SCR_RESET_SCENE;
	sscanf(text,"%*s%s",sceneName);
	scene_ = (xpScene *) world->find(sceneName,xpScene::getClassType());
	if ((!scene_) && (xpDebug))
		fprintf(stderr,"ERROR: Script could not find scene \"%s\"\n",sceneName);
	}
 else if (!strcasecmp(typeName,"resetworld"))
	{
	type_ = SCR_RESET_WORLD;
	}
 else if (!strcasecmp(typeName,"fly"))
	{
	char valstr[512];
	sscanf(text,"%*s%s",valstr);
	type_ = SCR_FLY;
	if (!strcasecmp(valstr,"off"))
		flag_ = 0;
	else if (!strcasecmp(valstr,"on"))
		flag_ = 1;
	else
		sscanf(text,"%*s%d",&flag_);
	}
 else if (!strcasecmp(typeName,"collide"))
	{
	char valstr[512];
	sscanf(text,"%*s%s",valstr);
	type_ = SCR_COLLIDE;
	if (!strcasecmp(valstr,"off"))
		flag_ = 0;
	else if (!strcasecmp(valstr,"on"))
		flag_ = 1;
	else
		sscanf(text,"%*s%d",&flag_);
	}
 else if (!strcasecmp(typeName,"attachnavigator"))
	{
	char nodeName[256];
	flag_ = 1;
	sscanf(text,"%*s%s%d",nodeName,&flag_);
	node_ = world_->xpNodePointer(world->find(nodeName,pfNode::getClassType()));
	type_ = SCR_ATTACH_NAV;
	if (!node_)
		fprintf(stderr,"ERROR: Script could not find attachnavigator node %s\n",
			nodeName);
	}
 else if (!strcasecmp(typeName,"releasenavigator"))
	{
	type_ = SCR_RELEASE_NAV;
	}
 else if (!strcasecmp(typeName,"call"))
	{
	char valstr[512];
	sscanf(text,"%*s%s",valstr);
	type_ = SCR_CALL;
	callCommand_ = pfStrdup(valstr);
	}
 else
	fprintf(stderr,"ERROR: Unknown script command \"%s\"\n",typeName);
}

void ScriptCommand::execute(void)
{
 if (type_ == SCR_SCENE_ON)
	{
	if (scene_)
		scene_->on();
	}
 else if (type_ == SCR_SCENE_OFF)
	{
	if (scene_)
		scene_->off();
	}
 else if (type_ == SCR_FADE_IN)
	{
	if (scene_)
		scene_->fadeIn();
	}
 else if (type_ == SCR_FADE_OUT)
	{
	if (scene_)
		scene_->fadeOut();
	}
 else if (type_ == SCR_NAV_SPEED)
	world_->navigator()->setTransSpeed(navSpeed_);
 else if (type_ == SCR_SKY)
	world_->setSkyColor(skyColor_[0],skyColor_[1],skyColor_[2]);
 else if (type_ == SCR_CLIP)
	world_->setClipDistance(clipDistance_[0],clipDistance_[1]);
 else if (type_ == SCR_CULL)
	world_->setCull(cullFlag_);
 else if (type_ == SCR_TELEPORT)
	{
	world_->navigator()->teleportTo(teleportPos_);
	if (teleportSetHeading_)
		world_->navigator()->setHeading(teleportHeading_);
	}
 else if (type_ == SCR_FOLLOW_PATH)
	{
	if (path_)
		world_->navigator()->followPath(path_,pathTime_,pathInitTime_);
	}
 else if (type_ == SCR_HEAD_PATH)
	{
	if (path_)
		world_->navigator()->followHeadPath(path_,pathTime_,pathInitTime_);
	}
 else if (type_ == SCR_ATTACH_NAV)
	{
	world_->navigator()->attachTo(node_);
	world_->navigator()->setWandMode(flag_);
	}
 else if (type_ == SCR_RELEASE_NAV)
	{
	world_->navigator()->release();
	world_->navigator()->setWandMode(1);
	}
 else if (type_ == SCR_FOG)
	pfCAVEMasterChan()->getESky()->setFog(PFES_GENERAL,fog_);
 else if (type_ == SCR_FOG_OFF)
	pfCAVEMasterChan()->getESky()->setFog(PFES_GENERAL,NULL);
 else if (type_ == SCR_RESET_SCENE)
	{
	if (scene_)
		xpWorldPointer->resetTree(scene_);
	}
 else if (type_ == SCR_RESET_WORLD)
	xpWorldPointer->resetTree(world_);
 else if (type_ == SCR_FLY)
	world_->navigator()->setFlyMode(flag_);
 else if (type_ == SCR_COLLIDE)
	world_->navigator()->setCollideMode(flag_);
 else if (type_ == SCR_CALL)
	world_->script()->message(callCommand_,NULL);
}




/*------------------------- Script Cue class ----------------------------*/

/*  This is a list of commands with an associated cue name; when a message
    with a cue's name is received, all of its commands are executed      */


class ScriptCue
	{
	public:
	 ScriptCue(char *name,xpWorld *world);
	 void addCommand(char *text);
	 void execute(void);
	 char * name(void) { return name_; };
	private:
	 char *name_;
	 xpWorld *world_;
	 pfList * commands_;
	};

ScriptCue::ScriptCue(char *name,xpWorld *world)
{
 world_ = world;
 name_ = pfStrdup(name,pfGetSharedArena());
 commands_ = new pfList;
}

void ScriptCue::addCommand(char *text)
{
 ScriptCommand *command = new ScriptCommand(text,world_);
 commands_->add(command);
}

void ScriptCue::execute(void)
{
 int i;
 for (i=0; i < commands_->getNum(); i++)
	((ScriptCommand *) commands_->get(i))->execute();
}





/*--------------------------- Script class ------------------------------*/


pfType *xpScript::classType_ = NULL; 

void xpScript::init(void)
{
 if (classType_ == NULL)
	{
        xpGroup::init();
        classType_ =  new pfType(xpGroup::getClassType(), "xpScript");
	}
}

xpScript::xpScript(xpWorld *world)
{
 setType(classType_);  // set the Performer type of this instance
 world_ = world;
 cues_ = new pfList;
 setName("Script");
}

void xpScript::loadFile(char *file)
{
 char path[PF_MAXSTRING], line[512];
 FILE *fp = NULL;
 ScriptCue *cue=NULL;
 if (!file)
	return;
 if (pfFindFile(file,path,R_OK))
	fp = fopen(path,"r");
 else
	{
	fprintf(stderr,"ERROR: xpScript could not find \"%s\"\n",file);
	return;
	}
 if (!fp)
	{
	perror(file);
	return;
	}
 while (fgets(line,512,fp))
	{
	if ((line[0] == '#') || (strspn(line," \t\n") == strlen(line)))
		;
	else if (line[0] == '\t')
		{
		if (cue)
			cue->addCommand(line);
		}
	else
		{
		char name[512];
		if (sscanf(line,"%s",name) > 0)
			{
			cue = new ScriptCue(name,world_);
			cues_->add(cue);
			}
		}
	}
 fclose(fp);
}


void xpScript::message(char *msgstring,xpNode *from)
{
 int i;
 for (i=0; i < cues_->getNum(); i++)
	{
	ScriptCue * cue = (ScriptCue *) cues_->get(i);
	if (!strcasecmp(msgstring,cue->name()))
		{
		if (xpDebug)
			printf("Script executing \"%s\"\n",cue->name());
		cue->execute();
		return;
		}
	}
 xpGroup::message(msgstring,from);
}
