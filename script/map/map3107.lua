local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.05
MapInfo.Camera.Z0 = 4
MapInfo.Camera.X1 = 4.05
MapInfo.Camera.Z1 = 11
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.1,
  Y0 = -2,
  Z0 = 7,
  X1 = -4.3,
  Y1 = 4,
  Z1 = 9,
  Action = 0,
  MapType = 31,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.1,
  Y0 = -2,
  Z0 = 5,
  X1 = 4.3,
  Y1 = 4,
  Z1 = 7,
  Action = 0,
  MapType = 31,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = 9.2,
  Radius = 0.2,
  Action = 1,
  MapType = 30,
  MapNo = 7,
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
  X = 0,
  Y = 0.0078,
  Z = 4.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -2.8521,
  Y = 0.0078,
  Z = 5.9949
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0862,
  Y = 0.0078,
  Z = 7.001
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.53,
  Y = 0.0078,
  Z = 7.283
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 47}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
