local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.8
MapInfo.Camera.Z0 = -4.3
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = 4.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = 0,
  Z0 = -4.2,
  X1 = 12,
  Y1 = 2,
  Z1 = -4.4,
  Action = 0,
  MapType = 15,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = 0,
  Z0 = 4.2,
  X1 = 12,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 15,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 9.5,
  Y = 0.0078,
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
  X = -14.897,
  Y = 0.5078,
  Z = -16.907999999999998
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 10.2168,
  Y = 0.0078,
  Z = -0.5593
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.8152,
  Y = 0.0078,
  Z = 1.3003
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.6565,
  Y = 0.5078,
  Z = -2.1606
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.5352,
  Y = 0.5078,
  Z = 1.3901
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(6)
