local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.05
MapInfo.Camera.Z0 = 5.8
MapInfo.Camera.X1 = 0.05
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = 5.9,
  X1 = 0,
  Y1 = 2,
  Z1 = 5.7,
  Action = 0,
  MapType = 26,
  MapNo = 9,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.1,
  Y0 = -2,
  Z0 = 5.5,
  X1 = -6.3,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 26,
  MapNo = 12,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = 5.5,
  X1 = 0.30000000000000004,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 26,
  MapNo = 14,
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
  X = -3.001,
  Y = 0.0078,
  Z = 10.7871
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
SetFieldBgmNo(8)
