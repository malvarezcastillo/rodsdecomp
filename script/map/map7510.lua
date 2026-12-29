local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -9.2
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = -2.8
MapInfo.Camera.Z1 = 3.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9,
  Y0 = -2,
  Z0 = -3.2,
  X1 = -3,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 75,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -5.7471,
  Y = 0.0078,
  Z = -0.4956,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 20,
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
  X = -1.3999,
  Y = 0.0078,
  Z = 13.1338
}
MapInfo.PosNum = local1
SetFieldBgmNo(7)
