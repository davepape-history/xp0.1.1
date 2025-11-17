#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "dpfStack.h"
#include "xpGlobals.h"
#include "xpNavigator.h"
#include "xpScript.h"
#include "xpWorld.h"
/***********   ADD NEW XPNODE TYPES HERE    ************/
#include "xpScene.h"
#include "xpDCS.h"
#include "xpTransform.h"
#include "xpGroup.h"
#include "xpLight.h"
#include "xpObject.h"
#include "xpSound.h"
#include "xpSwitch.h"
#include "xpGrabber.h"
#include "xpWandTrigger.h"
#include "xpUserTrigger.h"
#include "xpPointatTrigger.h"
#include "xpPoint.h"

char * xpVersion = "xp library Version 0.1.1; Compiled " __DATE__;


class xpTokenStream
	{
	public:
	 xpTokenStream(char *filename);
	 ~xpTokenStream(void);
	 int next(char *buf,int buflen);
	 char *filename(void) { return filename_; }
	private:
	 char *nextStringToken(char **string);
	 char *filename_;
	 FILE *fp_;
	 char linebuf_[1024];
	 char *linebufptr_;
	 int lineNumber_;
	};





/************************************************************************/
/* Performer type data
*/

pfType *xpWorld::classType_ = NULL; 

void xpWorld::init(void)
{
 if (classType_ == NULL)
	{
        pfScene::init();				/* Initialize the parent class */
        classType_ = new pfType(pfScene::getClassType(), "xpWorld");	/* Create the new pfType for this class, based on the parent class's type */
	dpfStack::init();
/***********   ADD NEW XPNODE TYPES HERE    ************/
	xpGroup::init();
	xpLight::init();
	xpNavigator::init();
	xpObject::init();
	xpSound::init();
	xpSwitch::init();
	xpTransform::init();
	xpWandTrigger::init();
	xpUserTrigger::init();
	xpPointatTrigger::init();
	xpScene::init();
	xpGrabber::init();
	xpDCS::init();
	xpPoint::init();
	}
}
/************************************************************************/


xpScript *xpWorld::Script = NULL; 

xpWorld::xpWorld(void)
{
 pfGeoState *gstate;
 setType(classType_);  /* set the Performer type of this instance */
 xpWorldPointer = this;
 gstate = new pfGeoState;
 gstate->setMode(PFSTATE_ENLIGHTING, PF_ON);
 gstate->setMode(PFSTATE_CULLFACE, PFCF_OFF);
 setGState(gstate);
 navigator_ = new xpNavigator;
 Script = new xpScript(this);
 addChild(navigator_);
 sky_ = new pfEarthSky;
 pfCAVEMasterChan()->setESky(sky_);
 nearClip_ = CAVENear;
 farClip_ = CAVEFar;
}

void xpWorld::loadScene(char *file)
{
 parseFile(file,navigator_);
}

void xpWorld::loadScript(char *file)
{
 Script->loadFile(file);
}

void xpWorld::setSkyColor(float r,float g,float b)
{
 sky_->setColor(PFES_CLEAR, r, g, b, 0.0);
}

void xpWorld::setClipDistance(float near,float far)
{
 nearClip_ = near;
 farClip_ = far;
}

void xpWorld::setCull(int cull)
{
 if (cull)
	getGState()->setMode(PFSTATE_CULLFACE, PFCF_BACK);
 else
	getGState()->setMode(PFSTATE_CULLFACE, PFCF_OFF);
}

xpNavigator * xpWorld::navigator(void)
{
 return navigator_;
}

xpScript * xpWorld::script(void)
{
 return Script;
}


int xpWorld::app(pfTraverser *trav)
{
 CAVENear = nearClip_;
 CAVEFar = farClip_;
 return pfScene::app(trav);
}

int xpWorld::needsApp(void)
{
 return TRUE;
}


#define STREQUAL(a,b)		(!strcmp(a,b))
#define STRNOTEQUAL(a,b)	(strcmp(a,b))
#define STRCASEEQUAL(a,b)	(!strcasecmp(a,b))

void xpWorld::parseFile(char *file,pfGroup *root)
{
 xpTokenStream *tokenStream;
 char token[512];
 dpfStack *parentStack = new dpfStack(sizeof(pfGroup *),8);
 pfList * nodeList = new pfList(sizeof(xpNode *),256);
 pfGroup *parent=root, *lastGroup=NULL;
 int i;
 tokenStream = new xpTokenStream(file);
 while (tokenStream->next(token,sizeof(token)))
	{
	if (STREQUAL(token,"{"))
		{
		parentStack->push(parent);
		if (!lastGroup)
			parent->addChild(lastGroup = new pfGroup);
		parent = lastGroup;
		lastGroup = NULL;
		}
	else if (STREQUAL(token,"}"))
		{
		if (!parentStack->isEmpty())
			parent = (pfGroup *)parentStack->pop();
		}
	else
		{
		xpNode * node = parseNode(token,tokenStream);
		if (node)
			{
			parent->addChild(node->pfnode());
			nodeList->add(node);
			if (node->pfnode()->isOfType(pfGroup::getClassType()))
				lastGroup = (pfGroup *) node->pfnode();
			else
				lastGroup = NULL;
			}
		}
	}
 for (i=0; i < nodeList->getNum(); i++)
	{
	xpNode * node = (xpNode *) nodeList->get(i);
	node->postInit(root,nodeList);
	}
 delete tokenStream;
 delete nodeList;
}

xpNode * xpWorld::parseNode(char *nodeType,xpTokenStream *tokenStream)
{
 char token[512];
 xpNode *node;
 node = createNode(nodeType);
 if (!node)
	return NULL;
 if (!tokenStream->next(token,sizeof(token)))   return node;		/* Should be (  */
 if (STRNOTEQUAL(token,"("))
	{
	fprintf(stderr,"ERROR: missing ( after \"%s\"\n",nodeType);
	return node;
	}
 if (!tokenStream->next(token,sizeof(token)))   return node;		/* Should be tag or )  */
 while (STRNOTEQUAL(token,")"))
	{
	char tag[512],value[512];
	strcpy(tag,token);
	if (!tokenStream->next(token,sizeof(token)))   break;	/* Should be =  */
	if (STRNOTEQUAL(token,"="))
		{
		fprintf(stderr,"ERROR: missing = in arguments for \"%s\"\n",nodeType);
		continue;
		}
	if (!tokenStream->next(token,sizeof(token)))   break;	/* Should be value  */
	strcpy(value,token);
	node->parseOption(tag,value);
	if (!tokenStream->next(token,sizeof(token)))   break;	/* Should be , or )  */
	if (STREQUAL(token,","))			/* If a , get next tag */
		if (!tokenStream->next(token,sizeof(token)))   break;	/* Should be tag  */
	}
 return node;
}

xpNode * xpWorld::createNode(char *typename)
{
/***********   ADD NEW XPNODE TYPES HERE    ************/
 if (STRCASEEQUAL(typename,"object"))
	return new xpObject;
 else if (STRCASEEQUAL(typename,"transform"))
	return new xpTransform;
 else if (STRCASEEQUAL(typename,"light"))
	return new xpLight;
 else if (STRCASEEQUAL(typename,"wandtrigger"))
	return new xpWandTrigger;
 else if (STRCASEEQUAL(typename,"usertrigger"))
	return new xpUserTrigger;
 else if (STRCASEEQUAL(typename,"pointattrigger"))
	return new xpPointatTrigger;
 else if (STRCASEEQUAL(typename,"group"))
	return new xpGroup;
 else if (STRCASEEQUAL(typename,"sound"))
	return new xpSound(xpVSS);
 else if (STRCASEEQUAL(typename,"switch"))
	return new xpSwitch;
 else if (STRCASEEQUAL(typename,"scene"))
	return new xpScene;
 else if (STRCASEEQUAL(typename,"grabber"))
	return new xpGrabber;
 else if (STRCASEEQUAL(typename,"dcs"))
	return new xpDCS;
 else if (STRCASEEQUAL(typename,"point"))
	return new xpPoint;
 else
	{
	fprintf(stderr,"ERROR: unknown node type \"%s\" - replacing with Group\n",typename);
	return new xpGroup;
	}
}


xpNode * xpWorld::xpNodePointer(pfNode *pfnode)
{
 if (!pfnode)
	return NULL;
/***********   ADD NEW XPNODE TYPES HERE
	       (only needed for direct subclasses of xpNode)  ************/
 if (pfnode->isOfType(xpGroup::getClassType()))
	return (xpGroup *) pfnode;
 else if (pfnode->isOfType(xpDCS::getClassType()))
	return (xpDCS *) pfnode;
 else if (pfnode->isOfType(xpLight::getClassType()))
	return (xpLight *) pfnode;
 else if (pfnode->isOfType(xpSwitch::getClassType()))
	return (xpSwitch *) pfnode;
 else if (pfnode->isOfType(xpTransform::getClassType()))
	return (xpTransform *) pfnode;
 else if (pfnode->isOfType(xpSound::getClassType()))
	return (xpSound *) pfnode;
 return NULL;
}


void xpWorld::resetTree(pfNode *node)
{
 xpNode *xpnode = xpNodePointer(node);
 if (xpnode)
	xpnode->reset();
 if (node->isOfType(pfGroup::getClassType()))
	{
	pfGroup *group = (pfGroup *)node;
	int i;
	for (i=0; i < group->getNumChildren(); i++)
		resetTree(group->getChild(i));
	}
}


void xpWorld::switchOffTree(pfNode *node)
{
 xpNode *xpnode = xpNodePointer(node);
 if (xpnode)
	xpnode->switchOff();
 if (node->isOfType(pfGroup::getClassType()))
	{
	pfGroup *group = (pfGroup *)node;
	int i;
	for (i=0; i < group->getNumChildren(); i++)
		switchOffTree(group->getChild(i));
	}
}



static pfNode * searchForNode(pfNode *node,char *name)
{
 if (!strcmp(node->getName(),name))
	return node;
 else  if (node->isOfType(pfGroup::getClassType()))
	{
	pfGroup *group = (pfGroup *)node;
	int i;
	for (i=0; i < group->getNumChildren(); i++)
		{
		pfNode *ret = searchForNode(group->getChild(i),name);
		if (ret)
			return ret;
		}
	}
 return NULL;
}


xpNode * xpWorld::findNodeByName(char *name,pfList *nodeList)
{
 if (!strcasecmp(name,"%script"))
	return Script;
 int i;
 for (i=0; i < nodeList->getNum(); i++)
	{
	xpNode *node = (xpNode *) nodeList->get(i);
	if (!strcasecmp(name,node->pfnode()->getName()))
		return node;
	}
#if 0
 pfNode *pfnode = xpWorldPointer->find(name,pfMemory::getClassType());
 if (pfnode)
	return xpWorldPointer->xpNodePointer(pfnode);
#else
 pfNode *pfnode = searchForNode(xpWorldPointer,name);
 if (pfnode)
	return xpWorldPointer->xpNodePointer(pfnode);
#endif
 return NULL;
}




#include <ctype.h>
#include <string.h>

#define STREQUAL(a,b)		(!strcmp(a,b))
#define STRNOTEQUAL(a,b)	(strcmp(a,b))
#define STRCASEEQUAL(a,b)	(!strcasecmp(a,b))



xpTokenStream::xpTokenStream(char *filename)
{
 char path[PF_MAXSTRING];
 if (pfFindFile(filename,path,R_OK))
	fp_ = fopen(path,"r");
 else
	fp_ = NULL;
 if (!fp_)
	{
	fprintf(stderr,"ERROR: xpTokenStream could not find file \"%s\"\n",filename);
	perror(filename);
	exit(1);
	}
 filename_ = strdup(filename);
 linebufptr_ = NULL;
 lineNumber_ = 0;
}


xpTokenStream::~xpTokenStream(void)
{
 fclose(fp_);
}


int xpTokenStream::next(char *buf,int buflen)
{
 while (1)
	{
	char *token;
	while (!linebufptr_)
		{
		if (!fgets(linebuf_,sizeof(linebuf_),fp_))
			return 0;
		lineNumber_++;
		if (linebuf_[0] != '#')
			linebufptr_ = linebuf_;
		}
	token = nextStringToken(&linebufptr_);
	if (!token)
		linebufptr_ = NULL;
	else
		{
		strncpy(buf,token,buflen);
		free(token);
		xpParserLineNumber = lineNumber_;
		xpParserFile = filename_;
		return 1;
		}
	}
}


char * xpTokenStream::nextStringToken(char **string)
{
 char *token,*returnVal;
 int tokenLength=0;
 token = *string + strspn(*string," \t\n");
 if (!*token)
	return NULL;
 if (strchr("(){}=,",*token))
	{
	tokenLength = 1;
	*string = token + 1;
	}
 else if (*token == '"')
	{
	token++;
	tokenLength = 0;
	while ((token[tokenLength] != '"') && (token[tokenLength]))
		tokenLength++;
	if (!token[tokenLength])
		fprintf(stderr,"ERROR: unclosed quotation mark in %s, line %d (%s)\n",token,lineNumber_,filename_);
	*string = token + tokenLength + 1;
	}
 else
	{
	tokenLength=0;
	while ((!strchr("(){}=, \t\n",token[tokenLength])) && (token[tokenLength]))
		tokenLength++;
	*string = token + tokenLength;
	}
 returnVal = (char *) malloc(tokenLength+1);
 strncpy(returnVal,token,tokenLength);
 returnVal[tokenLength] = '\0';
 return returnVal;
}
