LoadMesData("mes_guildnpc.msg")
local local1 = SearchUnitID(20, 66)
RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1)
if GetGameProgress() >= 601 and GetGameProgress() <= 603 then
  SetMes(2)
elseif GetGameProgress() >= 605 and GetGameProgress() < 700 then
  SetMes(3)
end
UnloadMesData()
