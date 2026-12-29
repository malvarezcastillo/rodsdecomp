local local1 = {}
LoadMesData("s0048f.msg")
local1.CLIANT = SearchUnitID(20, 79)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("バーゲル ", "Barghill　", "Barghill　", local1.CLIANT)
SetMes(0)
WaitTime(0.5)
UnloadMesData()
