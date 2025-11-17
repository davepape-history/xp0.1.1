#include <Performer/pf/pfTraverser.h>
#include <pfcave.h>
#include "xpGlobals.h"
#include "xpNavigator.h"
#include "sphereIsect.h"


#undef SPHERE_COLLIDE


pfType *xpNavigator::classType_ = NULL; 

void xpNavigator::init(void)
{
 if (classType_ == NULL)
	{
        xpGroup::init();
        classType_ =  new pfType(xpGroup::getClassType(), "xpNavigator");
	}
}

xpNavigator::xpNavigator(void)
{
 setType(classType_);  /* set the Performer type of this instance */
 transSpeed_ = 5.0f;
 rotSpeed_ = 90.0f;
 flyMode_ = 0;
 prevFlyButton_ = 0;
 collideMode_ = 1;
 prevCollideButton_ = 0;
 prevCollidePos_.set(0,0,5);
 position_.set(0,0,0);
 heading_ = 0;
 prevTime_ = -1;
 headPath_ = 0;
 wandEnabled_ = 1;
 attachNode_ = NULL;
 CAVESetOption(CAVE_PROJ_INCLUDENAVIGATION, 1);
}


void xpNavigator::reset(void)
{
 path_ = NULL;
 flyMode_ = 0;
 wandEnabled_ = 1;
 attachNode_ = NULL;
 resetCollision();
 xpGroup::reset();
}


void xpNavigator::setTransSpeed(float s)
{
 transSpeed_ = s;
}

void xpNavigator::setRotSpeed(float s)
{
 rotSpeed_ = s;
}


void xpNavigator::setFlyMode(int flag)
{
 flyMode_ = flag;
}

void xpNavigator::setCollideMode(int flag)
{
 collideMode_ = flag;
}


void xpNavigator::followPath(xpPath *path,float duration,float initTime)
{
 path_ = path;
 pathDuration_ = duration;
 pathStartTime_ = pfGetTime() + initTime;
 pathInitPos_ = position_;
 pathInitHeading_ = heading_;
 pathInitTime_ = initTime;
 headPath_ = 0;
 if (xpDebug)
	printf("Navigator starting path\n");
}

void xpNavigator::followHeadPath(xpPath *path,float duration,float initTime)
{
 path_ = path;
 pathDuration_ = duration;
 pathStartTime_ = pfGetTime() + initTime;
 pathInitPos_ = position_;
 pathInitHeading_ = heading_;
 pathInitTime_ = initTime;
 headPath_ = 1;
 if (xpDebug)
	printf("Navigator starting headpath\n");
}

void xpNavigator::teleportTo(pfVec3 pos)
{
 pfVec3 foot;
 CAVEGetPosition(CAVE_HEAD,foot.vec);
 foot[PF_Z] = 0;
 position_ = pos - foot;
 if (xpDebug)
	printf("Navigator teleporting to (%.2f,%.2f,%.2f)\n",position_[0],position_[1],position_[2]);
 resetCollision();
}


void xpNavigator::setHeadPosition(pfVec3 pos)
 {
 pfVec3 headTrackerPos, rotHeadTrackerPos;
 pfMatrix rotXform;
 CAVEGetPosition(CAVE_HEAD,headTrackerPos.vec);
 rotXform.makeRot(heading_,0,0,1);
 rotHeadTrackerPos.xformPt(headTrackerPos, rotXform);
 position_ = pos - rotHeadTrackerPos;
}


void xpNavigator::setHeading(float h)
{
 heading_ = h;
}


int xpNavigator::app(pfTraverser *trav)
{
 if (path_)
	pathNavigate();
 else
	{
	if (attachNode_)
		updateAttach();
	if (wandEnabled_)
		joystickNavigate();
	if (!flyMode_)
		checkGround();
	if (collideMode_)
		checkCollision();
	if (CAVEBUTTON1 && CAVEBUTTON3)
		{
		if (xpDebug)
			printf("Navigator resetting on button1/button3 command\n");
		position_.set(0,0,0);
		heading_ = 0;
		resetCollision();
		}
	if (xpKeyPressed(CAVE_FKEY,&prevFlyButton_))
		flyMode_ = !flyMode_;
	if (xpKeyPressed(CAVE_CKEY,&prevCollideButton_))
		{
		collideMode_ = !collideMode_;
		resetCollision();
		}
	}
 while (heading_ > 360.0f)
	heading_ -= 360.0f;
 while (heading_ < 0.0f)
	heading_ += 360.0f;
 CAVENavLock();
 CAVENavLoadIdentity();
 CAVENavTranslate(position_[0],position_[1],position_[2]);
 CAVENavRot(heading_,'z');
 CAVENavUnlock();
 if (CAVEgetbutton(CAVE_NKEY))
	printf("Navigator position: (%.3f, %.3f, %.3f)   heading: %.1f\n",position_[0],position_[1],position_[2],heading_);
 return xpGroup::app(trav);
}

int xpNavigator::needsApp(void)
{
 return TRUE;
}

void xpNavigator::pathNavigate(void)
{
 pfVec3 newPos;
 float t = pfGetTime() - pathStartTime_;
 if (t > pathDuration_)
	{
	path_ = NULL;
	prevTime_ = -1;
	resetCollision();
	return;
	}
 else if ((t < 0.0f) && (pathInitTime_ > 0.0f))
	{
	pfVec3 firstPos, firstDir;
	float firstHeading, alpha = (pathInitTime_ + t) / pathInitTime_;
	firstPos = path_->position(0.0);
	firstDir = path_->direction(0.0);
	firstHeading = pfArcTan2(-firstDir[0],firstDir[1]);
	newPos = alpha * firstPos + (1.0f-alpha) * pathInitPos_;
	if (firstHeading - pathInitHeading_ > 180.0f)
		pathInitHeading_ += 360.0f;
	else if (firstHeading - pathInitHeading_ < -180.0f)
		pathInitHeading_ -= 360.0f;
	heading_ = alpha * firstHeading + (1.0f-alpha) * pathInitHeading_;
	}
 else
	{
	pfVec3 newdir;
	newPos = path_->position(t/pathDuration_);
	newdir = path_->direction(t/pathDuration_);
	heading_ = pfArcTan2(-newdir[0],newdir[1]);
	}
 if (headPath_)
	setHeadPosition(newPos);
 else
	position_ = newPos;
}

void xpNavigator::joystickNavigate(void)
{
 float jx=CAVE_JOYSTICK_X,jy=CAVE_JOYSTICK_Y,dt,curTime=pfGetTime();
 if (prevTime_ < 0.0f)
	prevTime_ = curTime;
 dt = curTime - prevTime_;
 prevTime_ = curTime;
 if (fabs(jx) > 0.2f)
	heading_ -= jx * (fabs(jx)-0.2f) * rotSpeed_ * dt;
 if (fabs(jy) > 0.1f)
	{
	pfVec3 dir;
	CAVEGetVector(CAVE_WAND_FRONT_NAV,dir.vec);
	if (!flyMode_)
		dir[2] = 0;
	dir.normalize();
	position_ += dir * jy * transSpeed_ * dt;
	}
}

void xpNavigator::checkGround(void)
{
 pfSegSet segset;
 pfHit **hits[32];
 segset.activeMask = 1;
 segset.isectMask = XP_ISECT_FLOORMASK;
 segset.discFunc = NULL;
 segset.bound = NULL;
 segset.mode = PFTRAV_IS_PRIM;
 segset.segs[0].dir.set(0.0f, 0.0f, -1.0f);
 segset.segs[0].length = 5000.0f;
 CAVEGetPosition(CAVE_HEAD_NAV,segset.segs[0].pos.vec);
 if (isect(&segset, hits))
	{
	pfVec3 pnt, xpnt;
	pfMatrix xmat;
	(*hits[0])->query(PFQHIT_POINT, pnt.vec);
	(*hits[0])->query(PFQHIT_XFORM, (float*)xmat.mat);
	xpnt.xformPt(pnt, xmat);
	if (position_[PF_Z] > xpnt[PF_Z] + 2.0f)
		position_[PF_Z] -= 2.0f;
	else
		position_[PF_Z] = xpnt[PF_Z];
	}
}


void xpNavigator::checkCollision(void)
{
 pfVec3 headTrackerPos, rotHeadTrackerPos, curPos;
 pfMatrix rotXform;
 pfHit **hits[32];
 int OK;
 CAVEGetPosition(CAVE_HEAD,headTrackerPos.vec);
 rotXform.makeRot(heading_,0,0,1);
 rotHeadTrackerPos.xformPt(headTrackerPos, rotXform);
 curPos = rotHeadTrackerPos + position_;
 if (curPos.almostEqual(prevCollidePos_,.001))
	return;
 OK = positionOK(curPos,hits);
 if (OK)
	prevCollidePos_ = curPos;
 else
	{
#ifndef SPHERE_COLLIDE
	pfVec3 norm, moveDir, crossProd;
	pfMatrix xmat;
	(*hits[0])->query(PFQHIT_XFORM, (float*)xmat.mat);
	(*hits[0])->query(PFQHIT_NORM, norm.vec);
	norm.xformVec(norm, xmat);
	moveDir = curPos - prevCollidePos_;
	moveDir.normalize();
	crossProd.cross(moveDir,norm);
	heading_ += crossProd[2] * 10;
#endif
	position_ = prevCollidePos_ - rotHeadTrackerPos;
	}
}


int xpNavigator::positionOK(pfVec3 pos,pfHit **hits[32])
{
#ifdef SPHERE_COLLIDE
 pfSphere sphere;
 sphere.center = pos;
 sphere.radius = 2;
 return !sphereIsect(this,&sphere,XP_ISECT_WALLMASK);
#else
 pfSegSet segset;
 segset.isectMask = XP_ISECT_WALLMASK;
 segset.discFunc = NULL;
 segset.bound = NULL;
 segset.mode = PFTRAV_IS_PRIM | PFTRAV_IS_CULL_BACK | PFTRAV_IS_NORM;
 segset.activeMask = 1;
 segset.segs[0].makePts(prevCollidePos_,pos);
 segset.segs[0].length += 2 * CAVENear;
 return !isect(&segset, hits);
#endif
}


void xpNavigator::resetCollision(void)
{
 pfVec3 headTrackerPos;
 pfMatrix navXform;
 navXform.makeTrans(position_[0],position_[1],position_[2]);
 navXform.preRot(heading_,0,0,1,navXform);
 CAVEGetPosition(CAVE_HEAD,headTrackerPos.vec);
 prevCollidePos_.xformPt(headTrackerPos, navXform);
}


void xpNavigator::attachTo(xpNode *node)
{
 attachNode_ = node;
 if (attachNode_)
	{
	if (xpDebug)
		printf("Navigator attached to %s\n",node->pfnode()->getName());
	attachNode_->getTransform(attachNodePrevMatrix_);
	}
}

void xpNavigator::release(void)
{
 if (xpDebug)
	printf("Navigator released\n");
 attachNode_ = NULL;
}


void xpNavigator::updateAttach(void)
{
 pfMatrix prevInverse, newMatrix, delta;
 pfVec3 newPos;
 prevInverse.invertAff(attachNodePrevMatrix_);
 attachNode_->getTransform(newMatrix);
 delta = prevInverse * newMatrix;
 newPos.xformPt(position_,delta);
 position_ = newPos;
 attachNodePrevMatrix_ = newMatrix;
}


void xpNavigator::setWandMode(int flag)
{
 wandEnabled_ = flag;
}

