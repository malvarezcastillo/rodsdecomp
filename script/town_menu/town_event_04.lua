TownEventTbl = {}
if CheckGameFlag(96) == false then
  OnGameFlag(96)
end
if GetGameProgress() == 605 or GetGameProgress() == 800 then
  TownEventTbl.MapType = 4
  TownEventTbl.MapNo = 0
  TownEventTbl.PosX = 0.9
  TownEventTbl.PosY = 0.3578
  TownEventTbl.PosZ = -10.7
else
  TownEventTbl.MapType = 255
  TownEventTbl.MapNo = 0
  TownEventTbl.PosX = 0
  TownEventTbl.PosY = 0
  TownEventTbl.PosZ = 0
end
