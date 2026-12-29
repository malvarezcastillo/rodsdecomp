local local1 = 56
local local2 = 1
local local3 = 32
local local4 = SearchUnitID(20, 58)
local local5 = 105
LoadMesData("tre0000.msg")
SetMes(2)
WaitTime(0.5)
AddItem(22, local1, local2)
SetMes(local3)
WaitTime(0.5)
OnGameFlag(local5)
UnloadUnit(local4)
SetMapFlag(12)
UnloadMesData()
