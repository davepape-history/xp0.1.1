#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <iostream.h>
#include <Performer/pf/pfChannel.h>
#include <Performer/pf/pfLightSource.h>
#include <Performer/pf/pfDCS.h>
#include <Performer/pf/pfSwitch.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pfdu.h>
#include <Performer/pfutil.h>
#include <pfcave.h>
#include <dpfSound.h>
#include "xpWorld.h"
#include "xpScript.h"
#include "xpGlobals.h"


static void initGraphics(pfChannel *,void *);


static void dumpWin(pfChannel *chan,void *)
{
 char file[256];
 sprintf(file,"FRAME%04d.sgi",pfGetFrameCount());
 pfuSaveImage(file,0,0,320,240,0);
}


int main(int argc,char **argv)
{
 xpWorld *world;
 if (getenv("XPDEBUG"))
	xpDebug = 1;
 pfInit();
 xpWorld::init();
 pfCAVEConfig(&argc,argv,NULL);
 Iostream_init();
 if (argc < 2)
	{
	fprintf(stderr,"Usage: %s world-scene-file [script-file]\n",argv[0]);
	pfExit();
	}
 CAVEFar = 1000.;	
 if (CAVEConfig->Simulator)
	pfMultiprocess(PFMP_APPCULLDRAW);
 pfConfig();
 pfCAVEInitChannels();
 if (CAVEConfig->Simulator)
	pfCAVEMasterChan()->getFStats()->setClass(
			PFSTATS_ALL^PFSTATSHW_ENGFXPIPE_FILL, PFSTATS_ON);
 else
	pfCAVEMasterChan()->getFStats()->setClass(PFSTATS_ALL, PFSTATS_OFF);
 pfCAVEMasterChan()->setLODAttr(PFLOD_FADE, 100.0f);		/* Enable LOD fades */
 pfCAVEMasterChan()->setBinSort(PFSORT_TRANSP_BIN,PFSORT_BACK_TO_FRONT,NULL);
 xpVSS = new dpfSoundServer;
 if (getenv("SOUND_DIR"))
	xpVSS->setDefaultDirectory(getenv("SOUND_DIR"));
 world = new xpWorld;
 world->loadScene(argv[1]);
 if (argc > 2)
	world->loadScript(argv[2]);
 world->script()->message("BEGIN",NULL);
 pfCAVEMasterChan()->setScene(world);
 pfCAVEPreDrawFunc((pfChanFuncType)initGraphics);
 pfCAVEPostDrawFunc((pfChanFuncType)dumpWin);
 while (!CAVEgetbutton(CAVE_ESCKEY))
	{
	static int prevResetKey = 0, prevResetVSSKey = 0;
	pfSync();
	pfCAVEPreFrame();
	pfFrame();
	pfCAVEPostFrame();
	pfCAVEPreDrawFunc(NULL);
	if (xpKeyPressed(CAVE_RKEY,&prevResetKey))
		{
		world->resetTree(world);
		world->script()->message("BEGIN",NULL);
		}
	if (xpKeyPressed(CAVE_SKEY,&prevResetVSSKey))
		xpVSS->connect();
	}
 xpVSS->kill();
 pfCAVEHalt();
 pfuExitUtil();
 pfExit();
 return 0;
}


static void initGraphics(pfChannel *chan,void *)
{
/* This is needed to keep it from crashing an Impact when the textures exceed texture memory */
 pfList *texlist;
 int i,size;
 static int first=1;
 if (first)
	{
	texlist = pfuMakeSceneTexList(chan->getScene());
	pfuDownloadTexList(texlist, PFUTEX_SHOW);
	for (i=0, size=0; i < texlist->getNum(); i++)
		size += pfuGetTexSize((pfTexture *) texlist->get(i));
	printf("TOTAL TEXTURE SIZE: %d bytes\n",size);
	first = 0;
	}
}
