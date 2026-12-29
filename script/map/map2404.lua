local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -14
MapInfo.Camera.Z0 = -2.7
MapInfo.Camera.X1 = -2.5
MapInfo.Camera.Z1 = 4.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2.5,
  Z0 = -2.6,
  X1 = -9,
  Y1 = 2,
  Z1 = -2.8000000000000003,
  Action = 0,
  MapType = 24,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2.5,
  Z0 = 4.6,
  X1 = -9,
  Y1 = 2,
  Z1 = 4.8,
  Action = 0,
  MapType = 24,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2.5,
  Z0 = 4.6,
  X1 = 4,
  Y1 = 2,
  Z1 = 4.8,
  Action = 0,
  MapType = 24,
  MapNo = 9,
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
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.1169,
  Y = -0.4922,
  Z = 1.0022
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.6653,
  Y = 0.0078,
  Z = -0.6897
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.6653,
  Y = 0.0078,
  Z = 4.01
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 53}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
