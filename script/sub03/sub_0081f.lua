local local1 = {}
LoadMesData("s0081f.msg")
local1.CLIANT = SearchUnitID(20, 28)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジン ", "Gin　", "Gin　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
