local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = -3.9
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = 0,
  Z0 = 3.8,
  X1 = -4,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 15,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.8,
  Y0 = 0,
  Z0 = 4,
  X1 = -3.6,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 15,
  MapNo = 7,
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
  X = -6.5073,
  Y = 0.5078,
  Z = 6.5959
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.5,
  Y = 0.0078,
  Z = 6.4158
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.7468,
  Y = 0.0078,
  Z = 8.647
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.1489,
  Y = 0.0078,
  Z = 8.741
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 42}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 10
SetFieldBgmNo(6)
