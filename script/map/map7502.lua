local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -3.2
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = 3.15
MapInfo.Camera.Z1 = -8.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = -15,
  X1 = 3.4,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 75,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.0242,
  Y = 0.0078,
  Z = -12.6357,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 13,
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
  X = 12.0376,
  Y = 0.0078,
  Z = 0.334
}
MapInfo.PosNum = local1
SetFieldBgmNo(7)
