local local1 = 6
local local2 = 1
local local3 = 16
local local4 = 108
LoadMesData("tre0000.msg")
SetMes(2)
WaitTime(0.5)
if CheckGameFlag(local4) == false then
  if GetItemNum(0, local1) <= 99 - local2 then
    AddItem(0, local1, local2)
    SetMes(local3)
    OnGameFlag(local4)
  else
    SetMes(0)
  end
elseif CheckGameFlag(local4) == true then
  SetMes(1)
end
UnloadMesData()
