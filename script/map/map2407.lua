local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 8.5
MapInfo.Camera.Z0 = -3
MapInfo.Camera.X1 = 14
MapInfo.Camera.Z1 = 9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.4,
  Y0 = -2.5,
  Z0 = -3,
  X1 = 8.200000000000001,
  Y1 = 2,
  Z1 = 4.5,
  Action = 0,
  MapType = 24,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.5,
  Y0 = -2.5,
  Z0 = 9.1,
  X1 = 14,
  Y1 = 2,
  Z1 = 9.299999999999999,
  Action = 0,
  MapType = 24,
  MapNo = 11,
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
  X = 9.9177,
  Y = 0.0078,
  Z = 6.8381
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.9177,
  Y = -0.4922,
  Z = 1.0105
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 35}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
