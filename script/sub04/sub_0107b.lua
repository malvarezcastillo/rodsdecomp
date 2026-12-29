local local1 = {}
LoadMesData("s0107b.msg")
local1.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ミント ", "Mint 　", "Mint 　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
UnloadMesData()
ClearTalkInfo()
