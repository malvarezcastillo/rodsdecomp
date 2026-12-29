local local1 = {}
LoadMesData("s0046b.msg")
local1.CLIANT = SearchUnitID(1, 8)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
