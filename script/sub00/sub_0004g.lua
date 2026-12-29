LoadMesData("s0004g.msg")
local local1 = 37
local local2 = 10
if CheckGameFlag(417) == true then
  SetMes(6)
  WaitTime(0.5)
elseif CheckGameFlag(416) == true and local2 <= GetItemNum(1, local1) then
  SubItem(1, local1, local2)
  OnGameFlag(417)
  ChangeScript("/script/sub00/sub_0004g_2.lbn")
  return
elseif CheckGameFlag(416) == true and local2 > GetItemNum(1, local1) then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(416) == false then
  SetMes(0)
  WaitTime(0.5)
end
UnloadMesData()
