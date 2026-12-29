local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 6.7
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 9
MapInfo.Camera.Z1 = 7.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.65,
  Y0 = -2,
  Z0 = -5,
  X1 = 6.45,
  Y1 = 2,
  Z1 = -1,
  Action = 0,
  MapType = 19,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8.0374,
  Y = 0.25,
  Z = 7.44,
  Radius = 0.4,
  Action = 1,
  MapType = 20,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.0037,
  Y = 0,
  Z = -7.0027
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 8,
  Y = 0.0205,
  Z = -7.800000000000001
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = 5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = 3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = 1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0374,
  Y = 0.2573,
  Z = -5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(4)
