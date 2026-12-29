local local1 = {}
LoadMesData("s0082f.msg")
local1.CLIANT = SearchUnitID(20, 85)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マリー ", "Marie　", "Marie　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
