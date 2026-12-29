local local1 = {}
LoadMesData("s0042b.msg")
local1.CLIANT = SearchUnitID(20, 83)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("リックス ", "Rick　", "Rick　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
