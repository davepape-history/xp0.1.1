#ifndef _xpPath_h_
#define _xpPath_h_

#include <Performer/pr/pfLinMath.h>
#include <Performer/pr/pfList.h>

class xpPath
	{
	public:
	 xpPath(void);
	 virtual void readFile(char *file);
	 virtual void setDuration(float t);
	 virtual pfVec3 position(float t);
	 virtual pfVec3 direction(float t);
	protected:
	 pfList *points_;
	 float duration_;
	};

#endif
