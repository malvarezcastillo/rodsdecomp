local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.05
MapInfo.Camera.Z0 = -4.5
MapInfo.Camera.X1 = 4.15
MapInfo.Camera.Z1 = 3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.3,
  Y0 = -2.5,
  Z0 = 0.5,
  X1 = -4.1,
  Y1 = 2,
  Z1 = 3.5,
  Action = 0,
  MapType = 25,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.3,
  Y0 = -2.5,
  Z0 = -2.5,
  X1 = -4.1,
  Y1 = 2,
  Z1 = -0.5,
  Action = 0,
  MapType = 25,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2.5,
  Z0 = -3.5,
  X1 = 4.4,
  Y1 = 2,
  Z1 = -0.5,
  Action = 0,
  MapType = 25,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2.5,
  Z0 = 4,
  X1 = -1,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 25,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2.5,
  Z0 = 4,
  X1 = 2.5,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 25,
  MapNo = 7,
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
  X = -2.5127,
  Y = 0.0078,
  Z = -2.1257
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.5161,
  Y = 0.0078,
  Z = -1.7051
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.5442,
  Y = 0.0078,
  Z = 1.5085
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.3096,
  Y = 0.0078,
  Z = 1.5085
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
