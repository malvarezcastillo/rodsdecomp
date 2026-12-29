local local1 = {}
LoadMesData("s0045d.msg")
local1.CLIANT = SearchUnitID(20, 35)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("騎士団受付", "Martha　", "Martha　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
