LoadMesData("morrocc-town.msg")
if GetGameProgress() >= 402 then
  SetMes(5)
  UnloadMesData()
else
  SetMes(2)
  UnloadMesData()
end
