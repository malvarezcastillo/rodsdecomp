local local1 = {}
LoadMesData("s0040f.msg")
local1.CLIANT = SearchUnitID(20, 80)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("クリフ ", "Cliff　", "Cliff　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
