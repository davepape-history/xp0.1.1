#ifndef _xpWorld_h_
#define _xpWorld_h_

#include <Performer/pf/pfEarthSky.h>
#include <Performer/pf/pfScene.h>
#include "xpNode.h"

class xpWorld : public pfScene
	{
	public:
	 xpWorld(void);
	 virtual void loadScene(char *file);
	 virtual void loadScript(char *file);
	 virtual void setSkyColor(float r,float g,float b);
	 virtual void setClipDistance(float near,float far);
	 virtual void setCull(int cull);
	 virtual class xpNavigator *navigator(void);
	 virtual int app(pfTraverser*);
	 virtual int needsApp(void);
	 virtual xpNode * xpNodePointer(pfNode *pfnode);
	 virtual void resetTree(pfNode *node);
	 virtual void switchOffTree(pfNode *node);
	 static xpNode * findNodeByName(char *name,pfList *nodeList);
	 static class xpScript * script(void);
	 virtual void parseFile(char *file,pfGroup *root);
	protected:
	 virtual xpNode * parseNode(char *nodeType,class xpTokenStream *tokenStream);
	 virtual xpNode * createNode(char *typename);
	 class xpNavigator *navigator_;
	 pfEarthSky *sky_;
	 float nearClip_, farClip_;
	 static class xpScript *Script;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
