local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -4.1
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 4.1
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = 0,
  Z0 = 3.8,
  X1 = 4,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 15,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.2,
  Y0 = 0,
  Z0 = 4,
  X1 = -4.4,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 15,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = 0,
  Z0 = 4,
  X1 = 4.4,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 15,
  MapNo = 8,
  PosNo = -1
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
  X = -8.5,
  Y = 0.0078,
  Z = 11.4
}
MapInfo.PosNum = local1
SetFieldBgmNo(6)
