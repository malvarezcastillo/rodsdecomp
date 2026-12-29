local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 11.5
MapInfo.Camera.Z0 = -1.2
MapInfo.Camera.X1 = 2
MapInfo.Camera.Z1 = 8.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -1.1,
  X1 = 6,
  Y1 = 2,
  Z1 = -1.3,
  Action = 0,
  MapType = 27,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2,
  Z0 = 8.2,
  X1 = 11.5,
  Y1 = 2,
  Z1 = 8.4,
  Action = 0,
  MapType = 27,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.3,
  Y = 0.5078,
  Z = 0.66
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.3,
  Y = 0.5078,
  Z = 2.3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.5078,
  Z = 5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
