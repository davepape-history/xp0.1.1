CFLAGS = -I/usr/local/CAVE/include \
	-I/usr/local/audio \
	-I/netusr/disk5/evl/pape/include \
	-I/usr/include/CC \
	-DOPENGL -UIRISGL  -DSOUND \
	-O2 -32
C++FLAGS = $(CFLAGS)
LFLAGS = -O2 -32
LIBS = -L. -lxp \
	-L/netusr/disk5/evl/pape/lib/ -ldpf -ldcu \
	-L/usr/local/CAVE/lib -lpfcave_ogl \
	-L/usr/local/audio -lsnd \
	-lpfdu_ogl -lpfutil_ogl -lpf_ogl -lGL -lXi -lX11 -lm -lfpe -lC -limage



XPCLASSES = xpNavigator.o xpWorld.o xpScene.o sphereIsect.o \
	xpNode.o xpObject.o xpHighlight.o xpTransform.o xpLight.o \
	xpTrigger.o xpWandTrigger.o xpUserTrigger.o xpPointatTrigger.o \
	xpGroup.o xpSound.o xpSwitch.o \
	xpPath.o xpGrabber.o xpScript.o xpDCS.o xpPoint.o

LIBOBJECTS = xpGlobals.o xpUtils.o $(XPCLASSES)

XPOBJECTS = main.o

XPSRC = $(XPOBJECTS:.o=.c++)

XPHEADERS = xpGlobals.h $(XPCLASSES:.o=.h)


xp: $(XPOBJECTS) libxp.a
	$(C++) $(LFLAGS) -o xp $(XPOBJECTS) $(LIBS)



libxp.a: $(LIBOBJECTS)
	rm -f libxp.a
	ar ru libxp.a $(LIBOBJECTS)


depend:
	makedepend -- $(CFLAGS) -- $(XPSRC)


$(XPOBJECTS): $$(@:.o=.c++)


# Including this rule will automagically check out any source that has changed
#
#$(XPSRC) $(XPHEADERS): RCS/$$@,v
#	co $@




# DO NOT DELETE
