local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.85
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = -4.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.5999999999999996,
  Y0 = -2.5,
  Z0 = -12,
  X1 = 3.8,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 25,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2.5,
  Z0 = -4.1,
  X1 = 8.5,
  Y1 = 2,
  Z1 = -3.8999999999999995,
  Action = 0,
  MapType = 25,
  MapNo = 5,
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 5.9534,
  Y = 0.0078,
  Z = -11.1399
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.6191,
  Y = 0.0078,
  Z = -11.1399
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.0627,
  Y = 0.0078,
  Z = -8.3542
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.0435,
  Y = 0.0078,
  Z = -6.0554
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
