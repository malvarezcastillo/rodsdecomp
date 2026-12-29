local local1 = 61
local local2 = 1
local local3 = 51
local local4 = SearchUnitID(20, 58)
local local5 = 196
OnGameFlag(4000)
LoadMesData("tre0000.msg")
SetUnitMotion(local4, 14)
SetMes(2)
WaitTime(0.5)
PlaySe(63)
AddItem(22, local1, local2)
SetMes(local3)
WaitTime(0.5)
OnGameFlag(local5)
UnloadUnit(local4)
SetMapFlag(15)
UnloadMesData()
OffGameFlag(4000)
