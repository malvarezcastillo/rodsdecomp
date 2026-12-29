local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -10
MapInfo.Camera.Z0 = -8
MapInfo.Camera.X1 = -2.9
MapInfo.Camera.Z1 = 9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.8,
  Y0 = -2,
  Z0 = -7,
  X1 = -2.6,
  Y1 = 2,
  Z1 = -2,
  Action = 0,
  MapType = 29,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.8,
  Y0 = -2,
  Z0 = 2,
  X1 = -2.6,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 29,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -7,
  Y = 0,
  Z = 5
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
  X = -6.1707,
  Y = 0.0078,
  Z = 5.4033
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.8782,
  Y = 0.0078,
  Z = -0.48850000000000005
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.3511,
  Y = 0.0078,
  Z = -4.45
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 12}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 7
SetFieldBgmNo(4)
