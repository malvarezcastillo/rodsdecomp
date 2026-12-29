local local1 = {}
local local2, local3, local4
local1.SOGUARD = SearchUnitID(20, 12)
RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
LoadMesData("s0066.msg")
SetMes(43)
WaitTime(0.5)
UnloadMesData()
