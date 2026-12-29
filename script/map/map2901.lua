local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -8.1
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 5.1
MapInfo.Camera.Z1 = -9.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.2,
  Y0 = -2,
  Z0 = -20,
  X1 = -8.4,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 29,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.2,
  Y0 = -2,
  Z0 = -20,
  X1 = 5.4,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 29,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -2,
  Y = 0,
  Z = -16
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -1.2717,
  Y = 0.0078,
  Z = -15.987300000000001
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.7021,
  Y = 0.0078,
  Z = -15.2354
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.5598,
  Y = 0.0078,
  Z = -14.0696
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 7
SetFieldBgmNo(4)
