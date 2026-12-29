local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -22
MapInfo.Camera.Z0 = 7
MapInfo.Camera.X1 = -14
MapInfo.Camera.Z1 = 16
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -13.9,
  Y0 = -2,
  Z0 = 7,
  X1 = -13.700000000000001,
  Y1 = 2,
  Z1 = 10,
  Action = 0,
  MapType = 3,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = 6.9,
  X1 = -17,
  Y1 = 2,
  Z1 = 6.7,
  Action = 0,
  MapType = 3,
  MapNo = 3,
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
MapInfo.PosNum = local1
SetFieldBgmNo(3)
