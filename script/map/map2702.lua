local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.05
MapInfo.Camera.Z0 = 1000
MapInfo.Camera.X1 = 5.05
MapInfo.Camera.Z1 = -1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = -5.3,
  X1 = -0.3,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 27,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = -10,
  X1 = -0.3,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 27,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2,
  Z0 = -5.3,
  X1 = 5.3,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 27,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2,
  Z0 = -10,
  X1 = 5.3,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 27,
  MapNo = 3,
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
  X = 1.5,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.8,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.75,
  Y = 0.0078,
  Z = -8.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.75,
  Y = 0.0078,
  Z = -5.6
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
SetFieldBgmNo(8)
