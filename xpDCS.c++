#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include <Performer/pfdu.h>
#include "xpDCS.h"

pfType *xpDCS::classType_ = NULL; 

void xpDCS::init(void)
{
 if (classType_ == NULL)
	{
        pfDCS::init();
        classType_ =  new pfType(pfDCS::getClassType(), "xpDCS");
	}
}


xpDCS::xpDCS(void) : xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
 initMat_.makeIdent();
}


void xpDCS::parseOption(char *tag,char *val)
{
 if (!strcasecmp(tag,"translate"))
	{
	float x,y,z;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&x,&y,&z);
	setTrans(x,y,z);
	}
 else if (!strcasecmp(tag,"rotate"))
	{
	float h,p,r;
	sscanf(val,"%f%*[, \t]%f%*[, \t]%f",&p,&r,&h);
	setRot(h,p,r);
	}
 else if (!strcasecmp(tag,"scale"))
	{
	float s;
	sscanf(val,"%f",&s);
	setScale(s);
	}
 else
	xpNode::parseOption(tag,val);
}


void xpDCS::postInit(pfGroup *root,pfList *nodeList)
{
 getMat(initMat_);
 xpNode::postInit(root,nodeList);
}


void xpDCS::message(char *msgstring,xpNode *from)
{
 if (!strncmp(msgstring,"translate",9))
	{
	float x,y,z;
	sscanf(msgstring,"%*s%f%f%f\n",&x,&y,&z);
	setTrans(x,y,z);
	}
 else if (!strncmp(msgstring,"rotate",6))
	{
	float h,p,r;
	sscanf(msgstring,"%*s%f%f%f\n",&p,&r,&h);
	setRot(h,p,r);
	}
 else if (!strncmp(msgstring,"scale",5))
	{
	float s;
	sscanf(msgstring,"%*s%f\n",&s);
	setScale(s);
	}
 else
	xpNode::message(msgstring,from);
}


void xpDCS::reset(void)
{
 setMat(initMat_);
 xpNode::reset();
}


void xpDCS::setPosQuat(xpPosQuat posquat)
{
 pfMatrix mat;
 mat.makeQuat(posquat.quat);
 mat.postTrans(mat,posquat.pos[0],posquat.pos[1],posquat.pos[2]);
 setMat(mat);
}


void xpDCS::interpPosQuat(float alpha,xpPosQuat posquat0,xpPosQuat posquat1)
{
 pfVec3 newPos;
 pfQuat newQuat;
 pfMatrix mat;
 newPos = alpha * posquat1.pos + (1.0f-alpha) * posquat0.pos;
 newQuat.slerp(alpha, posquat0.quat, posquat1.quat);
 mat.makeQuat(newQuat);
 mat.postTrans(mat,newPos[0],newPos[1],newPos[2]);
 setMat(mat);
}

void xpDCS::changeCoordSystem(pfNode *other)
{
 pfMatrix dcsMat, otherMat, invOtherMat;
 xpNode::getPFNodeTransform(other,otherMat);
 invOtherMat.invertAff(otherMat);
 getTransform(dcsMat);
 dcsMat *= invOtherMat;
 setMat(dcsMat);
}

xpPosQuat xpDCS::posQuat(void)
{
 pfMatrix mat;
 xpPosQuat posquat;
 pfCoord coord;
 getMat(mat);
 mat.getOrthoCoord(&coord);
 posquat.pos = coord.xyz;
 mat.getOrthoQuat(posquat.quat);
 return posquat;
}
