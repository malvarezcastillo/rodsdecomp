local local1 = {}
LoadMesData("s0036k.msg")
local1.CLIANT = SearchUnitID(20, 59)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("犬", "Dog　", "Dog　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
