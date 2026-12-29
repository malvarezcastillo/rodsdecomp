local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -10
MapInfo.Camera.Z0 = 5.65
MapInfo.Camera.X1 = -2.85
MapInfo.Camera.Z1 = 11
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.6,
  Y0 = -2.5,
  Z0 = 6,
  X1 = -2.8,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 35,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2.5,
  Z0 = 5.6,
  X1 = -9,
  Y1 = 2,
  Z1 = 5.8,
  Action = 0,
  MapType = 35,
  MapNo = 4,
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -8.2998,
  Y = 0.0078,
  Z = 8.5522
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.1719,
  Y = 0.0078,
  Z = 8.3643
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.668,
  Y = 0.0078,
  Z = 8.0823
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 2
SetFieldBgmNo(4)
