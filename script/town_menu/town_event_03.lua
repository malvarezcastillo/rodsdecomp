TownEventTbl = {}
if GetGameProgress() == 601 and CheckGameFlag(18) == false then
  TownEventTbl.MapType = 3
  TownEventTbl.MapNo = 5
  TownEventTbl.PosX = -5
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = 14.8
else
  TownEventTbl.MapType = 255
  TownEventTbl.MapNo = 0
  TownEventTbl.PosX = 0
  TownEventTbl.PosY = 0
  TownEventTbl.PosZ = 0
end
