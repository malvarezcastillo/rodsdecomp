local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -9.1
MapInfo.Camera.Z0 = -9.2
MapInfo.Camera.X1 = -2.95
MapInfo.Camera.Z1 = -3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.9,
  Y0 = -2,
  Z0 = -15,
  X1 = -2.8,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -2.9,
  X1 = 0,
  Y1 = 2,
  Z1 = -2.8,
  Action = 0,
  MapType = 17,
  MapNo = 3,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.3494,
  Y = 0.5078,
  Z = -5.7769
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 40}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 3
SetFieldBgmNo(6)
