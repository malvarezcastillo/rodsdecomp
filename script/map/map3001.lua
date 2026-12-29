local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = -4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = -5.5,
  Radius = 0.2,
  Action = 1,
  MapType = 32,
  MapNo = 3,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 1,
  Z = -8.9,
  Radius = 0.2,
  Action = 1,
  MapType = 73,
  MapNo = 0,
  PosNo = 2
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1.5,
  Y = 0.0078,
  Z = -5.2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.5078,
  Z = 2.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
SetFieldBgmNo(7)
