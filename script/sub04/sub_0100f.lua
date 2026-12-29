local local1 = {}
LoadMesData("s0100f.msg")
local1.KEY_SHARMAN = SearchUnitID(20, 78)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local1.KEY_SHARMAN)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
