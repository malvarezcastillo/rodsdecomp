local local1 = {}
LoadMesData("s0084f.msg")
local1.CLIANT = SearchUnitID(20, 3)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジェニー ", "Jenny　", "Jenny　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
