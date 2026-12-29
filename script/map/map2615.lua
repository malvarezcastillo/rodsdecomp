local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.95
MapInfo.Camera.Z0 = 5.8
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 5.9,
  X1 = 12,
  Y1 = 2,
  Z1 = 5.7,
  Action = 0,
  MapType = 26,
  MapNo = 11,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.9,
  Y0 = -2,
  Z0 = 5.5,
  X1 = 5.7,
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
  X = 6.98,
  Y = 0.0078,
  Z = 7.2153
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.833,
  Y = 0.0078,
  Z = 10.7871
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.9949,
  Y = 0.0078,
  Z = 6.8394
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.9949,
  Y = 0.0078,
  Z = 9.4712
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
