local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 9.9
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = -5.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9.8,
  Y0 = -2,
  Z0 = -16,
  X1 = 9.6,
  Y1 = 4,
  Z1 = -10,
  Action = 0,
  MapType = 28,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 13,
  Y0 = -2,
  Z0 = -5.3,
  X1 = 18,
  Y1 = 4,
  Z1 = -5.1,
  Action = 0,
  MapType = 28,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 13,
  Y = 0,
  Z = -14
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
  X = 11.5581,
  Y = 0.0078,
  Z = -12.7994
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.0959,
  Y = 0.0078,
  Z = -16.3713
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 17.3809,
  Y = 0.0078,
  Z = -14.2473
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 16.0105,
  Y = 0.0078,
  Z = -11.614
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 7
SetFieldBgmNo(4)
