local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2
MapInfo.Camera.Z0 = -1.3
MapInfo.Camera.X1 = -1000
MapInfo.Camera.Z1 = 2.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -1.2,
  X1 = -7,
  Y1 = 2,
  Z1 = -1.4,
  Action = 0,
  MapType = 27,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8,
  Y0 = -2,
  Z0 = 3,
  X1 = -2,
  Y1 = 2,
  Z1 = 3.1999999999999997,
  Action = 0,
  MapType = 27,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.2024,
  Y = 0.5078,
  Z = 8.8787,
  Radius = 0.2,
  Action = 1,
  MapType = 77,
  MapNo = 24,
  PosNo = 4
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
  X = -10,
  Y = 0.5078,
  Z = 1.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.4,
  Y = 0.5078,
  Z = 2
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
