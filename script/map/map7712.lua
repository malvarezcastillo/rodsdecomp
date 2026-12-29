local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.15
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = 3.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = 3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 77,
  MapNo = 13,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 77,
  MapNo = 17,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 77,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = -3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 77,
  MapNo = 11,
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
