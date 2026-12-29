local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 8.85
MapInfo.Camera.Z0 = 8.7
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2,
  Z0 = 8.8,
  X1 = 15,
  Y1 = 2,
  Z1 = 8.6,
  Action = 0,
  MapType = 77,
  MapNo = 19,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.8,
  Y0 = -2,
  Z0 = 9,
  X1 = 8.6,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 77,
  MapNo = 23,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 13.5,
  Y = 0.0078,
  Z = 12.8,
  Radius = 0.2,
  Action = 1,
  MapType = 27,
  MapNo = 9,
  PosNo = 4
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.6,
  Y = 0.5078,
  Z = 9
}
MapInfo.PosNum = local1
SetFieldBgmNo(8)
