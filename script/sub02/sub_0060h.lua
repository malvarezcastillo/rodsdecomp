local local1 = {}
LoadMesData("s0060h.msg")
local1.CLIANT = SearchUnitID(20, 10)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("青年 ", "Young Man　", "Young Man　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
