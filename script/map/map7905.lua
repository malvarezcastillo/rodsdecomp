local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.5
MapInfo.Camera.Z0 = -3.5
MapInfo.Camera.X1 = 3.5
MapInfo.Camera.Z1 = 3.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 79,
  MapNo = 15,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.5,
  Y = 0.0078,
  Z = 3.5,
  Radius = 0.2,
  Action = 1,
  MapType = 14,
  MapNo = 2,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 1,
  Z = 1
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
  X = 1.09,
  Y = 0.0078,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 7.3,
  Y = 0.0078,
  Z = -9.700000000000001
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
