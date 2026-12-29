OnGameFlag(4000)
LoadMesData("field_npc.msg")
if SearchUnitID(20, 35) ~= -1 then
  RegistTalkInfoL("兵士", "Soldier　", "Soldier　", SearchUnitID(20, 35))
end
if CheckGameFlag(32) == false then
  SetMes(1)
else
  SetMes(0)
end
UnloadMesData()
ClearTalkInfo()
OffGameFlag(4000)
