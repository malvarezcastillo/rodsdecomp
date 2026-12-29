local local1 = {}
local local2, local3, local4
LoadMesData("s0053d.msg")
local1.PUTT = SearchUnitID(20, 2)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("プット ", "Pott　", "Pott　", local1.PUTT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
