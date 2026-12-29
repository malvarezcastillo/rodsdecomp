local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.85
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = 9.2
MapInfo.Camera.Z1 = 3.15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 9,
  Y1 = 3,
  Z1 = -3.4,
  Action = 0,
  MapType = 75,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 9,
  Y1 = 3,
  Z1 = 3.4,
  Action = 0,
  MapType = 75,
  MapNo = 17,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.8,
  Y0 = -2,
  Z0 = -3,
  X1 = 2.6,
  Y1 = 3,
  Z1 = 3,
  Action = 0,
  MapType = 75,
  MapNo = 11,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 7.4265,
  Y = 0.0078,
  Z = -1.9226,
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
  X = 13.4404,
  Y = 0.0078,
  Z = 6.4385
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.48,
  Y = 0.0078,
  Z = -1.54
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.48,
  Y = 0.0078,
  Z = 0
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)
