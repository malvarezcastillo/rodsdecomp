local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -4.1
MapInfo.Camera.Z0 = -9.7
MapInfo.Camera.X1 = 4.1
MapInfo.Camera.Z1 = -5.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.2,
  Y0 = -2,
  Z0 = -11.5,
  X1 = -4.4,
  Y1 = 2,
  Z1 = -3.5,
  Action = 0,
  MapType = 80,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2,
  Z0 = -11.5,
  X1 = 4.4,
  Y1 = 2,
  Z1 = -3.5,
  Action = 0,
  MapType = 80,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0,
  Z = 9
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
SetFieldBgmNo(4)
