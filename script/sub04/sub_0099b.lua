local local1 = {}
LoadMesData("s0099b.msg")
local1.KEY_SHARMAN = SearchUnitID(20, 13)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local1.KEY_SHARMAN)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
