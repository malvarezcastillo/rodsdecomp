OnGameFlag(4000)
local local1 = 17
local local2 = 54
local local3 = 1
local local4 = 101
local local5 = SearchUnitID(20, 58)
local local6 = 157
LoadMesData("tre0000.msg")
SetUnitMotion(local5, 14)
SetMes(2)
WaitTime(0.5)
PlaySe(63)
SetMes(local4)
WaitTime(0.5)
if CheckItemAdd(local1, local2, local3) == 0 then
  AddItem(local1, local2, local3)
  OnGameFlag(local6)
  UnloadUnit(local5)
else
  SetMes(5)
  WaitTime(0.5)
  SetUnitMotion(local5, 1)
end
UnloadMesData()
OffGameFlag(4000)
