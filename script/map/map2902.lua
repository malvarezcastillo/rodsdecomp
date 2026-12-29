local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4.9
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 19
MapInfo.Camera.Z1 = -9.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = -2,
  Z0 = -20,
  X1 = 4.6,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 29,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -9.3,
  X1 = 20,
  Y1 = 2,
  Z1 = -9.1,
  Action = 0,
  MapType = 29,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 14,
  Y = 0,
  Z = -16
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 10.9644,
  Y = 0.0078,
  Z = -15.7178
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.1001,
  Y = 0.0078,
  Z = -15.7178
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.2881,
  Y = 0.0078,
  Z = -11.2061
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 13}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
