local local1 = {}
LoadMesData("s0106b.msg")
local1.SOGUARD = SearchUnitID(20, 12)
RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
SetMes(0)
WaitTime(0.5)
UnloadMesData()
