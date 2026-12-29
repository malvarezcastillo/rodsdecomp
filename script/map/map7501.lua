local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -9.15
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = -2.8
MapInfo.Camera.Z1 = -8.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9.2,
  Y0 = -2,
  Z0 = -15,
  X1 = -9.4,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 75,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -8.8,
  X1 = -3,
  Y1 = 2,
  Z1 = -8.6,
  Action = 0,
  MapType = 75,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.5,
  Y = 0.0078,
  Z = -14
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.45,
  Y = 0.0078,
  Z = -13.68
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.35,
  Y = 0.0078,
  Z = -11.2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.8,
  Y = 0.0078,
  Z = -10.9
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 58}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 54}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
