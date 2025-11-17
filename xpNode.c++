#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pf/pfSCS.h>
#include "xpGlobals.h"
#include "xpWorld.h"
#include "xpNode.h"

static int callPreDraw(pfTraverser *,void *);
static int callPostDraw(pfTraverser *,void *);

xpNode::xpNode(pfNode *node)
{
 pfnode_ = node;
}

pfNode * xpNode::pfnode(void)
{
 return pfnode_;
}


void xpNode::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"name"))
	{
	pfnode_->setName(val);
	}
 else
	fprintf(stderr,"ERROR: %s node \"%s\": unknown option \"%s\""
		"  (file %s, line #%d)\n",pfnode_->getTypeName(),
		pfnode_->getName(), tag, xpParserFile, xpParserLineNumber);
}

void xpNode::postInit(pfGroup *,pfList *)
{
 pfNodeTravFuncType pre=NULL,post=NULL;
 if (needsPreDraw())
	pre = callPreDraw;
 if (needsPostDraw())
	post = callPostDraw;
 if ((pre) || (post))
	{
	pfnode_->setTravFuncs(PFTRAV_DRAW,pre,post);
	pfnode_->setTravData(PFTRAV_DRAW,this);
	}
}


void xpNode::message(char *message,xpNode *from)
{
 if (!strcasecmp(message,"reset"))
	xpWorldPointer->resetTree(pfnode_);
 else if (xpDebug)
	{
	printf("\"%s\" got message \"%s\" from ",pfnode_->getName(),message);
	if (from)
		printf("\"%s\"\n",from->pfnode()->getName());
	else
		printf("unknown node\n");
	}
}


void xpNode::getTransform(pfMatrix & retmat)
{
 pfNode *node = pfnode_;
 retmat.makeIdent();
 while (node)
	{
	if (node->isOfType(pfSCS::getClassType()))
		{
		pfMatrix scsmat;
		((pfSCS *)node)->getMat(scsmat);
		retmat *= scsmat;
		}
	if (node->getNumParents())
		node = node->getParent(0);
	else
		node = NULL;
	}
}


void xpNode::getPFNodeTransform(pfNode *node,pfMatrix & retmat)
{
 retmat.makeIdent();
 while (node)
	{
	if (node->isOfType(pfSCS::getClassType()))
		{
		pfMatrix scsmat;
		((pfSCS *)node)->getMat(scsmat);
		retmat *= scsmat;
		}
	if (node->getNumParents())
		node = node->getParent(0);
	else
		node = NULL;
	}
}


static int callPreDraw(pfTraverser *trav,void *node)
{
 return ((xpNode *)node)->preDraw(trav);
}

int xpNode::preDraw(pfTraverser *)
{
 return PFTRAV_CONT;
}

int xpNode::needsPreDraw(void)
{
 return 0;
}


static int callPostDraw(pfTraverser *trav,void *node)
{
 return ((xpNode *)node)->postDraw(trav);
}

int xpNode::postDraw(pfTraverser *)
{
 return PFTRAV_CONT;
}

int xpNode::needsPostDraw(void)
{
 return 0;
}


void xpNode::reset(void)
{
}


void xpNode::switchOff(void)
{
}


void xpNode::getLocalPosition(CAVEID sensor,pfTraverser *trav,pfVec3 & vec)
{
 pfMatrix mat,invmat;
 pfVec3 pos;
 CAVEGetPosition(sensor,pos.vec);
 trav->getMat(mat);
 invmat.invertAff(mat);
 vec.xformPt(pos,invmat);
}

