local local1 = {}
LoadMesData("s0050b.msg")
local1.CLIANT = SearchUnitID(20, 89)
RegistTalkInfoL("フォン老師", "Master Phuong　", "Master Phuong　", local1.CLIANT, 120)
SetMes(0)
WaitTime(0.5)
ClearTalkInfo()
UnloadMesData()
