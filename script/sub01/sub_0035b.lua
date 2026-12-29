local local1 = {}
LoadMesData("s0035b.msg")
local1.CLIANT = SearchUnitID(20, 15)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("親方", "Boss　", "Boss　", local1.CLIANT)
SetMes(0)
ClearTalkInfo()
UnloadMesData()
