#include <Performer/pr/pfGeoSet.h>
#include <Performer/pf/pfGeode.h>
#include "xpHighlight.h"

/************************************************************************/
/* Performer type data
*/

pfType *xpHighlight::classType_ = NULL; 

void xpHighlight::init(void)
{
 if (classType_ == NULL)
	{
        pfSwitch::init();				/* Initialize the parent class */
        classType_ =  new pfType(pfSwitch::getClassType(), "xpHighlight");	/* Create the new pfType for this class, based on the parent class's type */
	}
}
/************************************************************************/


pfGeoState * xpHighlight::classGState_ = NULL;

xpHighlight::xpHighlight(void)
{
 setType(classType_);  /* set the Performer type of this instance */
 if (!classGState_)
	classGState_ = new pfGeoState;
 verts_ = NULL;
 makeBox();
}


void xpHighlight::makeBox(void)
{
 pfGeode *geode = new pfGeode;
 pfGeoSet *gset = new pfGeoSet;
 verts_ = (pfVec3 *) pfMalloc(8 * sizeof(pfVec3),pfGetSharedArena());
 int *lengths = (int *) pfMalloc(4 * sizeof(int),pfGetSharedArena());
 ushort *ilist_v = (ushort *) pfMalloc(16 * sizeof(ushort),pfGetSharedArena());
 pfVec4 *color = (pfVec4 *) pfMalloc(sizeof(pfVec4),pfGetSharedArena());
 ushort *ilist_c = (ushort *) pfMalloc(1 * sizeof(ushort),pfGetSharedArena());
 gset->setPrimType(PFGS_LINESTRIPS);
 gset->setNumPrims(4);
 lengths[0] = 10;
 lengths[1] = 2;
 lengths[2] = 2;
 lengths[3] = 2;
 gset->setPrimLengths(lengths);
 verts_[0].set(0,0,0);  verts_[1].set(0,0,0);  verts_[2].set(0,0,0);  verts_[3].set(0,0,0);
 verts_[4].set(0,0,0);  verts_[5].set(0,0,0);  verts_[6].set(0,0,0);  verts_[7].set(0,0,0);
 ilist_v[0] = 0;   ilist_v[1] = 1;   ilist_v[2] = 2;   ilist_v[3] = 3;   ilist_v[4] = 0;
   ilist_v[5] = 4;   ilist_v[6] = 5;   ilist_v[7] = 6;   ilist_v[8] = 7;   ilist_v[9] = 4;
 ilist_v[10] = 1;   ilist_v[11] = 5;
 ilist_v[12] = 2;   ilist_v[13] = 6;
 ilist_v[14] = 3;   ilist_v[15] = 7;
 gset->setAttr(PFGS_COORD3, PFGS_PER_VERTEX, verts_, ilist_v);
 color->set(1,0,0,1);
 ilist_c[0] = 0;
 gset->setAttr(PFGS_COLOR4, PFGS_OVERALL, color, ilist_c);
 gset->setGState(classGState_);
 gset->setLineWidth(2.0);
 geode->addGSet(gset);
 addChild(geode);
}


void xpHighlight::setBox(pfBox * box)
{
 if (!verts_)
	return;
 verts_[0] = box->min;
 verts_[1][0] = box->max[0];  verts_[1][1] = box->min[1];  verts_[1][2] = box->min[2];
 verts_[2][0] = box->max[0];  verts_[2][1] = box->max[1];  verts_[2][2] = box->min[2];
 verts_[3][0] = box->min[0];  verts_[3][1] = box->max[1];  verts_[3][2] = box->min[2];
 verts_[4][0] = box->min[0];  verts_[4][1] = box->min[1];  verts_[4][2] = box->max[2];
 verts_[5][0] = box->max[0];  verts_[5][1] = box->min[1];  verts_[5][2] = box->max[2];
 verts_[6] = box->max;
 verts_[7][0] = box->min[0];  verts_[7][1] = box->max[1];  verts_[7][2] = box->max[2];
}
