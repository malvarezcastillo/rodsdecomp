LoadMesData("pro0200.msg")
if CheckGameFlag(1944) == true and CheckGameFlag(1947) == false then
  SetMes(20)
  WaitTime(0.5)
  UnloadMesData()
elseif GetGameProgress() == 200 then
  SetMes(16)
  WaitTime(0.5)
  UnloadMesData()
elseif GetGameProgress() > 200 and GetGameProgress() <= 203 then
  SetMes(17)
  WaitTime(0.5)
  UnloadMesData()
elseif GetGameProgress() == 204 then
  ChangeScript("/script/event/evt_0209.lbn")
  return
elseif GetGameProgress() >= 400 and GetGameProgress() <= 402 and CheckGameFlag(330) == true then
  SetMes(20)
  WaitTime(0.5)
  UnloadMesData()
elseif GetGameProgress() > 204 and GetGameProgress() < 799 then
  SetMes(18)
  WaitTime(0.5)
  UnloadMesData()
else
  SetMes(16)
  WaitTime(0.5)
  UnloadMesData()
end
