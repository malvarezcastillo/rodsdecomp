local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = 14
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 11.5,
  Y0 = -2.5,
  Z0 = -5.1,
  X1 = 13.5,
  Y1 = 2.5,
  Z1 = -5.3,
  Action = 0,
  MapType = 16,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2.5,
  Z0 = -3,
  X1 = 4.7,
  Y1 = 2.5,
  Z1 = -0.5,
  Action = 0,
  MapType = 16,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2.5,
  Z0 = 5.1,
  X1 = 9.5,
  Y1 = 2.5,
  Z1 = 5.3,
  Action = 0,
  MapType = 16,
  MapNo = 8,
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
  X = 11.5881,
  Y = 1.0078,
  Z = -2.9126
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.1782,
  Y = 1.0078,
  Z = -2.1606
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.1704,
  Y = 1.0078,
  Z = -2.1606
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.5464,
  Y = 0.5078,
  Z = 4.5249
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.1443,
  Y = 0.5078,
  Z = 2.6331
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.0764,
  Y = 0.5078,
  Z = 1.7871
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(6)
