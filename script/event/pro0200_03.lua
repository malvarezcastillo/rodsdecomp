LoadMesData("pro0200.msg")
if GetGameProgress() == 200 then
  SetMes(2)
  UnloadMesData()
  ChangeScript("/script/event/evt_0201.lbn")
  return
elseif GetGameProgress() >= 201 and GetGameProgress() <= 203 then
  SetMes(11)
  UnloadMesData()
elseif GetGameProgress() >= 204 then
  SetMes(10)
  UnloadMesData()
end
