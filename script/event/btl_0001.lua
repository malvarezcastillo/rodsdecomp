if GetGameProgress() == 203 then
  ChangeScript("/script/event/evt_0205.lbn")
  return
elseif GetGameProgress() == 202 then
  LoadMesData("btlmes.msg")
  SetMes(0)
  WaitTime(0.5)
  UnloadMesData()
end
