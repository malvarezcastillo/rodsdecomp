local local1 = {}
LoadMesData("s0076b.msg")
local1.CLIANT = SearchUnitID(20, 84)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ガイ ", "Guy　", "Guy　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
