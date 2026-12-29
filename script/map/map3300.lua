local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 1,
  Z = 0,
  Radius = 10,
  Action = 0,
  MapType = 0,
  MapNo = 1,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 3,
  Y = 1,
  Z = 3,
  Radius = 10,
  Action = 0,
  MapType = 0,
  MapNo = 2,
  PosNo = 3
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
SetFieldBgmNo(5)
