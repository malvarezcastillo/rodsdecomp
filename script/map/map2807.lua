local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 10
MapInfo.Camera.Z0 = -5.8
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 9.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 13,
  Y0 = -2,
  Z0 = -5.7,
  X1 = 18,
  Y1 = 4,
  Z1 = -5.9,
  Action = 0,
  MapType = 28,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 13,
  Y0 = -2,
  Z0 = 9.2,
  X1 = 18,
  Y1 = 4,
  Z1 = 9.4,
  Action = 0,
  MapType = 28,
  MapNo = 10,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 15,
  Y = 0,
  Z = -2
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
  X = 14.6353,
  Y = 0.0078,
  Z = -2.3901
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.7632,
  Y = 0.0078,
  Z = -1.1682
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.3533,
  Y = 0.0078,
  Z = 2.1216
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.1992,
  Y = 0.0078,
  Z = 6.8213
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 12}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 13}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 7
SetFieldBgmNo(4)
