TownEventTbl = {}
if GetGameProgress() == 300 or GetGameProgress() == 505 and CheckGameFlag(23) == false then
  TownEventTbl.MapType = 0
  TownEventTbl.MapNo = 1
  TownEventTbl.PosX = -12.6
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = 0.1
elseif GetGameProgress() == 304 then
  TownEventTbl.MapType = 0
  TownEventTbl.MapNo = 7
  TownEventTbl.PosX = -12.6
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = 0.1
else
  TownEventTbl.MapType = 255
  TownEventTbl.MapNo = 0
  TownEventTbl.PosX = 0
  TownEventTbl.PosY = 0
  TownEventTbl.PosZ = 0
end
