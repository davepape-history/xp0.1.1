#include <stdio.h>
#include <math.h>
#include <string.h>
#include <bstring.h>
#include <malloc.h>
#include "xpGroup.h"

pfType *xpGroup::classType_ = NULL; 

void xpGroup::init(void)
{
 if (classType_ == NULL)
	{
        pfGroup::init();
        classType_ =  new pfType(pfGroup::getClassType(), "xpGroup");
	}
}


xpGroup::xpGroup(void) : xpNode(this)
{
 setType(classType_);  // set the Performer type of this instance
}
