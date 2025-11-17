#include <stdio.h>
#include <math.h>
#include <dpfCatmullRomCurve.h>
#include "xpPath.h"

xpPath::xpPath(void)
{
 points_ = new pfList(sizeof(void *),256);
 duration_ = 1.0f;
}

void xpPath::setDuration(float t)
{
 if (fabs(t) > 1e-4)
	duration_ = t;
}

void xpPath::readFile(char *file)
{
 char path[PF_MAXSTRING];
 FILE *fp=NULL;
 if (!file)
	return;
 if (pfFindFile(file,path,R_OK))
	{
	if (fp = fopen(path,"r"))
		{
		char line[512];
		while (fgets(line,sizeof(line),fp))
			{
			pfVec3 *v = new pfVec3;
			sscanf(line,"%f%f%f",&v->vec[0],&v->vec[1],&v->vec[2]);
			points_->add(v);
			}
		}
	else
		perror(path);
	}
 else
	fprintf(stderr,"ERROR: xpPath could not find \"%s\"\n",file);
}

pfVec3 xpPath::position(float t)
{
 pfVec3 val(0,0,0);
 int numPoints = points_->getNum();
 float fIndex, frac;
 int index;
 if (numPoints <= 0)
	return val;
 fIndex = t * (numPoints-1) / duration_;
 index = fIndex;
 frac = fIndex - index;
 if (index < 0)
	val = *((pfVec3 *)points_->get(0));
 else if (index > numPoints-2)
	val = *((pfVec3 *)points_->get(numPoints-1));
 else
	{
#if 1
	dpfCatmullRomCurve curve;
	pfVec3 cpt0,cpt1,cpt2,cpt3;
	cpt1 = *((pfVec3 *)points_->get(index));
	cpt2 = *((pfVec3 *)points_->get(index+1));
	if (index > 0)
		cpt0 = *((pfVec3 *)points_->get(index-1));
	else
		cpt0 = cpt1;
	if (index < numPoints-2)
		cpt3 = *((pfVec3 *)points_->get(index+2));
	else
		cpt3 = cpt2;
	curve.setControlPoints(cpt0,cpt1,cpt2,cpt3);
	val = curve.value(frac);
#else
	pfVec3 v1,v2;
	v1 = *((pfVec3 *)points_->get(index));
	v2 = *((pfVec3 *)points_->get(index+1));
	val.combine((1.0f-frac),v1,frac,v2);
#endif
	}
 return val;
}

pfVec3 xpPath::direction(float t)
{
 pfVec3 val(0,-1,0),v1,v2;
 int numPoints = points_->getNum();
 float fIndex,frac;
 int index;
 if (numPoints <= 0)
	return val;
 fIndex = t * (numPoints-1) / duration_;
 index = fIndex;
 frac = fIndex - index;
 if (index < 0)
	{
	index = 0;
	frac = 0;
	}
 else if (index > numPoints-2)
	{
	index = numPoints-2;
	frac = 0;
	}
#if 1
 dpfCatmullRomCurve curve;
 pfVec3 cpt0,cpt1,cpt2,cpt3;
 cpt1 = *((pfVec3 *)points_->get(index));
 cpt2 = *((pfVec3 *)points_->get(index+1));
 if (index > 0)
	cpt0 = *((pfVec3 *)points_->get(index-1));
 else
	cpt0 = cpt1;
 if (index < numPoints-2)
	cpt3 = *((pfVec3 *)points_->get(index+2));
 else
	cpt3 = cpt2;
 curve.setControlPoints(cpt0,cpt1,cpt2,cpt3);
 val = curve.tangent(frac);
#else
 v1 = *((pfVec3 *)points_->get(index));
 v2 = *((pfVec3 *)points_->get(index+1));
 val = v2 - v1;
 val.normalize();
#endif
 return val;
}
