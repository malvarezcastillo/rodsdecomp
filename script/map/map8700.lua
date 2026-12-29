local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = -4,
  Radius = 0.2,
  Action = 1,
  MapType = 10,
  MapNo = 8,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = 0,
  Radius = 0.2,
  Action = 1,
  MapType = 70,
  MapNo = 0,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.2,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 14,
  Y = 0.0078,
  Z = 16.4
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 0.20000000000000007
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
