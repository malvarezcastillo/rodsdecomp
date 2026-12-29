LoadMesData("s0032.msg")
local local1 = GetRand(0, 3)
if local1 == 0 then
  SetMes(9)
  WaitTime(0.5)
elseif local1 == 1 then
  SetMes(10)
  WaitTime(0.5)
elseif local1 == 2 then
  SetMes(11)
  WaitTime(0.5)
elseif local1 == 3 then
  SetMes(12)
  WaitTime(0.5)
  OnGameFlag(1927)
  SetMainQuestID(71)
  OnGameFlag(342)
end
UnloadMesData()
