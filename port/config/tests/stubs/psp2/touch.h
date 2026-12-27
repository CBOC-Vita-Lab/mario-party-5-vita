#include <stdint.h>
typedef struct { int minDispX,minDispY,maxDispX,maxDispY; } SceTouchPanelInfo;
typedef struct { short x,y; } SceTouchReport;
typedef struct { unsigned reportNum; SceTouchReport report[8]; } SceTouchData;
#define SCE_TOUCH_PORT_BACK 1
#define SCE_TOUCH_PORT_FRONT 0
#define SCE_TOUCH_SAMPLING_STATE_START 1
int sceTouchSetSamplingState(int,int); int sceTouchGetPanelInfo(int,SceTouchPanelInfo*); int sceTouchPeek(int,SceTouchData*,int);
