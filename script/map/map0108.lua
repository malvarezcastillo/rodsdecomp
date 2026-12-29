local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.8,
  Y0 = -2,
  Z0 = 6,
  X1 = 5.6,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 1,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 5.8,
  X1 = 18,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 1,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8.96,
  Y = 0.0078,
  Z = 9.8,
  Radius = 0.2,
  Action = 1,
  MapType = 40,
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
  X = 0.3268,
  Y = 0.0078,
  Z = 1.2886
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
