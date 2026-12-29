local local1 = {}
LoadMesData("s0090b.msg")
local1.KKNIGHT = SearchUnitID(20, 11)
RegistTalkInfoL("騎士団長", "Commander　", "Commander　", local1.KKNIGHT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
