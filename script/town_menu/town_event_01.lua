TownEventTbl = {}
if CheckGameFlag(94) == false then
  OnGameFlag(94)
end
if GetGameProgress() == 405 then
  TownEventTbl.MapType = 1
  TownEventTbl.MapNo = 7
  TownEventTbl.PosX = 0
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = 14
elseif CheckGameFlag(1933) == true and CheckGameFlag(1934) == false then
  TownEventTbl.MapType = 1
  TownEventTbl.MapNo = 1
  TownEventTbl.PosX = -0.0171
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = -12.4895
elseif CheckGameFlag(1940) == true and CheckGameFlag(1941) == false then
  TownEventTbl.MapType = 1
  TownEventTbl.MapNo = 1
  TownEventTbl.PosX = -0.0171
  TownEventTbl.PosY = 0.0078
  TownEventTbl.PosZ = -12.4895
else
  TownEventTbl.MapType = 255
  TownEventTbl.MapNo = 1
  TownEventTbl.PosX = 0
  TownEventTbl.PosY = 0
  TownEventTbl.PosZ = 0
end
