LoadMesData("pro0200.msg")
if GetGameProgress() >= 200 and GetGameProgress() <= 203 then
  SetMes(14)
  UnloadMesData()
elseif GetGameProgress() >= 204 and GetGameProgress() <= 404 then
  SetMes(15)
  UnloadMesData()
elseif GetGameProgress() >= 405 and CheckGameFlag(2000) == false then
else
  SetMes(15)
  UnloadMesData()
end
