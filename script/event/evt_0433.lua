local local1 = {}
local1.x, local1.y, local1.z = 0
OpenTacticsWindow(-1)
LoadMesData("d0433.msg")
local1.RUCIFY = SearchUnitID(2)
RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
SetEventMoveSpeedRate(0, 0.6)
SetMes(0)
WaitTime(0.5)
local1.x, local1.y, local1.z = GetUnitPos(0)
if local1.z >= 4.5 then
  MoveUnit(0, 0, 0, -1, true)
  WaitMoveUnit(0)
elseif local1.z <= -4.5 then
  MoveUnit(0, 0, 0, 1, true)
  WaitMoveUnit(0)
elseif local1.x >= 4.5 then
  MoveUnit(0, -1, 0, 0, true)
  WaitMoveUnit(0)
end
WaitTime(0.5)
