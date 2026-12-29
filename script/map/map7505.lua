local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -9.15
MapInfo.Camera.Z0 = -9.3
MapInfo.Camera.X1 = -2.85
MapInfo.Camera.Z1 = -2.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9,
  Y0 = -2,
  Z0 = -9.2,
  X1 = -3,
  Y1 = 2,
  Z1 = -9.4,
  Action = 0,
  MapType = 75,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9,
  Y0 = -2,
  Z0 = -2.8,
  X1 = -3,
  Y1 = 2,
  Z1 = -2.6,
  Action = 0,
  MapType = 75,
  MapNo = 10,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9.2,
  Y0 = -2,
  Z0 = -9,
  X1 = -9.4,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 75,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.8,
  Y0 = -2,
  Z0 = -9,
  X1 = -2.6,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 75,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -6.9944,
  Y = 0.0078,
  Z = -8.1638,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 20,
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
  X = 1.9119,
  Y = 0.0078,
  Z = 10.2642
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.8,
  Y = 0.0078,
  Z = -5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.8,
  Y = 0.0078,
  Z = -5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
