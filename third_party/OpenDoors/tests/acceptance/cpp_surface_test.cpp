#include <OpenDoor.h>
#include <ODStat.h>

extern "C" tODControl *acceptance_cpp_control(void)
{
    tODInputEvent event = {};
    tODEditOptions options = {};
    OD_PERSONALITY_PROC *builtins[] = {
        PER_OPENDOORS, PER_OD_ONEROW, PER_PCBOARD, PER_RA, PER_WILDCAT
    };
    (void)builtins;
    (void)event;
    (void)options;
    return od_control_get();
}
