local local1 = 58
local local2 = 1
local local3 = 35
local local4 = SearchUnitID(20, 58)
local local5 = 106
LoadMesData("tre0000.msg")
SetMes(2)
WaitTime(0.5)
AddItem(22, local1, local2)
SetMes(local3)
WaitTime(0.5)
OnGameFlag(local5)
UnloadUnit(local4)
SetMapFlag(18)
SetMapFlag(19)
SetMapFlag(20)
SetMapFlag(21)
UnloadMesData()
