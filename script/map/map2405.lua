local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -3.5
MapInfo.Camera.Z0 = -2.5
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = 4.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.1,
  Y0 = -2.5,
  Z0 = -2.5,
  X1 = 4.3,
  Y1 = 2,
  Z1 = 4.5,
  Action = 0,
  MapType = 24,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.2578,
  Z = 1,
  Radius = 0.2,
  Action = 1,
  MapType = 23,
  MapNo = 0,
  PosNo = 1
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
  X = 0,
  Y = 0.0078,
  Z = 1.9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
SetFieldBgmNo(8)
