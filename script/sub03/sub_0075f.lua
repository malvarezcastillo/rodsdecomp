local local1 = {}
LoadMesData("s0075f.msg")
local1.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ビーゲル ", "Biger　", "Biger　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
