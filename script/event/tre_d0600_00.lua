local local1 = 55
local local2 = 1
local local3 = 34
local local4 = SearchUnitID(20, 58)
local local5 = 100
LoadMesData("tre0000.msg")
SetMes(2)
WaitTime(0.5)
AddItem(22, local1, local2)
SetMes(local3)
WaitTime(0.5)
OnGameFlag(local5)
UnloadUnit(local4)
SetMapFlag(35)
UnloadMesData()
