#ifndef _xpHighlight_h_
#define _xpHighlight_h_

#include <Performer/pr/pfGeoMath.h>
#include <Performer/pr/pfGeoState.h>
#include <Performer/pf/pfSwitch.h>

class xpHighlight : public pfSwitch
	{
	public:
	 xpHighlight(void);
	 void makeBox(void);
	 void setBox(pfBox * box);
	private:
	 pfVec3 *verts_;
	 static pfGeoState * classGState_;
	/* Stuff required to make this a Performer class */
	public:
	 static void init(void);
	 static pfType* getClassType(void){ return classType_; };
	private:
	 static pfType* classType_;
	};

#endif
