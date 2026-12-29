local local1 = {}
LoadMesData("s0087f.msg")
local1.CLIANT = SearchUnitID(20, 42)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("リー師範 ", "Master Li　", "Master Li　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
