LoadMesData("pro0200.msg")
if GetGameProgress() >= 200 and GetGameProgress() <= 203 then
  SetMes(3)
  UnloadMesData()
elseif GetGameProgress() >= 204 then
  SetMes(12)
  UnloadMesData()
end
