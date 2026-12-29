LoadMesData("mes_guildnpc.msg")
local local1 = SearchUnitID(20, 46)
RegistTalkInfoL("ゲイルズ ", "Gales　", "Gales　", local1)
if GetGameProgress() >= 601 and GetGameProgress() <= 603 then
  SetMes(0)
elseif GetGameProgress() >= 605 and GetGameProgress() < 700 then
  SetMes(1)
end
UnloadMesData()
