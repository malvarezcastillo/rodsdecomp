OnGameFlag(4000)
LoadMesData("field_npc.msg")
if SearchUnitID(20, 34) ~= -1 then
  RegistTalkInfoL("兵士", "Soldier　", "Soldier　", SearchUnitID(20, 34))
end
SetMes(3)
UnloadMesData()
ClearTalkInfo()
OffGameFlag(4000)
