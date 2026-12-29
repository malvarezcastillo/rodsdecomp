LoadMesData("geffen-town.msg")
if GetGameProgress() >= 300 and GetGameProgress() <= 399 then
  SetMes(2)
  UnloadMesData()
elseif GetGameProgress() >= 400 then
  SetMes(4)
  UnloadMesData()
end
