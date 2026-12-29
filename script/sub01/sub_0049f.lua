local local1 = {}
LoadMesData("s0049f.msg")
local1.CLIANT = SearchUnitID(20, 24)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("アーシェル ", "Ashley　", "Ashley　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
