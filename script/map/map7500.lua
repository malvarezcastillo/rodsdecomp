local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -15.2
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = -9.05
MapInfo.Camera.Z1 = -8.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.8,
  Y0 = -2,
  Z0 = -15,
  X1 = -9,
  Y1 = 2,
  Z1 = -8.6,
  Action = 0,
  MapType = 75,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -13.9336,
  Y = 0.0078,
  Z = -14.1643,
  Radius = 0.2,
  Action = 1,
  MapType = 30,
  MapNo = 7,
  PosNo = 6
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -13.5911,
  Y = 0.0078,
  Z = -10.8984,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 18,
  PosNo = 5
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 10.5803,
  Y = 0.0078,
  Z = 6.1445
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 8.9
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(7)
