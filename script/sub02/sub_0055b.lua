LoadMesData("s0055.msg")
if CheckGameFlag(1946) == false then
  SetMes(26)
  WaitTime(0.5)
elseif CheckGameFlag(1947) == false then
  SetMes(90)
  WaitTime(0.5)
  AddMoney(5000)
  PlaySe(32, 127)
  SetMes(91)
  WaitTime(0.5)
  SetMes(92)
  WaitTime(0.5)
  OnGameFlag(1947)
  SetMainQuestID(60)
  AddGuildFame(50)
else
  SetMes(92)
  WaitTime(0.5)
end
UnloadMesData()
