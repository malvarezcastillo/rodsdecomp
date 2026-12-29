local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.2
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = 0.15
MapInfo.Camera.Z1 = -5.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = -12,
  X1 = 0.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 13,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -5.8,
  X1 = 0,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 13,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.0569,
  Y = 0.0078,
  Z = -10.1372
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.6882,
  Y = 0.0078,
  Z = -7.6406
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.8235,
  Y = 0.0078,
  Z = -10.2324
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
SetFieldBgmNo(5)
