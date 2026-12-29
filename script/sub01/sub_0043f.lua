local local1 = {}
LoadMesData("s0043f.msg")
local1.CLIANT = SearchUnitID(20, 82)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジーダ ", "Zeeter　", "Zeeter　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
