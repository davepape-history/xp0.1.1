#include <pfcave.h>
#include "xpGlobals.h"


int xpKeyPressed(int key,int *prevVal)
{
 int val, retVal;
 val = CAVEgetbutton((CAVEDevice)key);
 retVal =  (val) && (!*prevVal);
 *prevVal = val;
 return retVal;
}
