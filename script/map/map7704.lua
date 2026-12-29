local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 8.85
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = -9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.8,
  Y0 = -2,
  Z0 = -15,
  X1 = 8.6,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 77,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2,
  Z0 = -8.8,
  X1 = 15,
  Y1 = 2,
  Z1 = -8.6,
  Action = 0,
  MapType = 77,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
SetFieldBgmNo(8)
