#ifndef _xpNode_h_
#define _xpNode_h_

#include <pfcave.h>
#include <Performer/pf/pfTraverser.h>
#include <Performer/pf/pfNode.h>
#include <Performer/pr/pfList.h>


class xpNode
	{
	public:
	 xpNode(pfNode *);
	 virtual pfNode *pfnode(void);
	 virtual void parseOption(char *tag,char *val);
	 virtual void postInit(pfGroup *,pfList *);
	 virtual void message(char *message,xpNode *from);
	 virtual void getTransform(pfMatrix & mat);
	 static void getPFNodeTransform(pfNode *node,pfMatrix & retmat);
	 virtual int preDraw(pfTraverser *);
	 virtual int needsPreDraw(void);
	 virtual int postDraw(pfTraverser *);
	 virtual int needsPostDraw(void);
	 virtual void reset(void);
	 virtual void switchOff(void);
	 static void getLocalPosition(CAVEID sensor,pfTraverser *trav,pfVec3 & vec);
	private:
	 pfNode *pfnode_;
	};


#endif
