local local1 = {}
LoadMesData("s0072f.msg")
local1.CLIANT = SearchUnitID(20, 84)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
