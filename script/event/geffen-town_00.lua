LoadMesData("geffen-town.msg")
if GetGameProgress() >= 300 and GetGameProgress() <= 399 then
  SetMes(0)
  UnloadMesData()
elseif GetGameProgress() >= 400 and GetGameProgress() <= 499 then
  SetMes(4)
  UnloadMesData()
elseif GetGameProgress() >= 500 then
  SetMes(9)
  UnloadMesData()
end
