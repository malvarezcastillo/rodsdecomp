local local1 = {}
local local2, local3, local4
LoadMesData("s0110b.msg")
local1.LEICHEL = SearchUnitID(20, 85)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("レイチェル ", "Rachel　", "Rachel　", local1.LEICHEL)
SetMes(0)
WaitTime(0.5)
SetMes(1)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
