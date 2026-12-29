local local1 = {}
LoadMesData("s0035f.msg")
local1.CLIANT = SearchUnitID(20, 15)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("親方", "Boss　", "Boss　", local1.CLIANT, 130)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
