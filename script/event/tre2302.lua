local local1 = 11
local local2 = 1
local local3 = 82
local local4 = SearchUnitID(20, 58)
local local5 = 169
OnGameFlag(4000)
LoadMesData("tre0000.msg")
SetMes(2)
WaitTime(0.5)
SetUnitMotion(local4, 14)
AddItem(8, local1, local2)
SetMes(local3)
WaitTime(0.5)
OnGameFlag(local5)
UnloadUnit(local4)
UnloadMesData()
OffGameFlag(4000)
