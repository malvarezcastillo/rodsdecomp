local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -15.2
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = -8.8
MapInfo.Camera.Z1 = 3.15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -3.2,
  X1 = -9,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 75,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 3.2,
  X1 = -9,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 75,
  MapNo = 14,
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
  X = -13.5,
  Y = 0.0078,
  Z = -1.35
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -13.5,
  Y = 0.0078,
  Z = 0.15
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10,
  Y = 0.0078,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.2,
  Y = 0.0078,
  Z = 0.39
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 54}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)
