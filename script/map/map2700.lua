local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -0.9
MapInfo.Camera.X1 = -6.95
MapInfo.Camera.Z1 = -1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -0.8,
  X1 = -7,
  Y1 = 2,
  Z1 = -0.6,
  Action = 0,
  MapType = 27,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.9,
  Y0 = -2,
  Z0 = -10,
  X1 = -6.7,
  Y1 = 2,
  Z1 = -11,
  Action = 0,
  MapType = 27,
  MapNo = 1,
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
  X = -8.7,
  Y = 0.5078,
  Z = -11.4
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8,
  Y = 0.5078,
  Z = -6.3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10,
  Y = 0.5078,
  Z = -4.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10,
  Y = 0.5078,
  Z = -3.2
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
