local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.8
MapInfo.Camera.Z0 = -9.3
MapInfo.Camera.X1 = 9.2
MapInfo.Camera.Z1 = -2.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = -9.2,
  X1 = 9,
  Y1 = 2,
  Z1 = -9.4,
  Action = 0,
  MapType = 75,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = -2.8,
  X1 = 9,
  Y1 = 2,
  Z1 = -2.6,
  Action = 0,
  MapType = 75,
  MapNo = 12,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 7.592,
  Y = 0.0078,
  Z = -5.0659,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 18,
  PosNo = 5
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 10.5132,
  Y = 0.0078,
  Z = 4.2632
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.17,
  Y = 0.0078,
  Z = -7.17
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5,
  Y = 0.0078,
  Z = -7.8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.98,
  Y = 0.0078,
  Z = -5.2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.92,
  Y = 0.0078,
  Z = -5.8
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 58}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
