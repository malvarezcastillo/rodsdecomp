LoadMesData("s0033d.msg")
local local1 = {}
local1.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ソニア ", "Sonya　", "Sonya　", local1.CLIANT)
SetMes(0)
OnGameFlag(721)
UnloadMesData()
