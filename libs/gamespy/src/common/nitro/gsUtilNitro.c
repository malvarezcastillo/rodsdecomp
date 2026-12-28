///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#include <gs/common/gsCommon.h>

time_t time(time_t *timer)
{
	time_t tim;

	tim = (time_t)OS_TicksToSeconds(OS_GetTick());

	if(timer)
		*timer = tim;

	return tim;
}

gsi_i64 gsiStringToInt64(const char *theNumberStr)
{
	return atoll(theNumberStr);
}


void gsiInt64ToString(char theNumberStr[33], gsi_i64 theNumber)
{
	// you want to fit the number!
	// give me a valid string!
	GS_ASSERT(theNumberStr != NULL);

	sprintf(theNumberStr, "%lld", theNumber);
}
