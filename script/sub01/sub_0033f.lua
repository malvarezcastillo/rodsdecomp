local local1 = {}
LoadMesData("s0033f.msg")
local1.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ソニア ", "Sonya　", "Sonya　", local1.CLIANT)
SetMes(0)
UnloadMesData()
