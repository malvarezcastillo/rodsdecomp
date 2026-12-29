local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4.8
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 15.2
MapInfo.Camera.Z1 = 14.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = 0,
  Z0 = 3.8,
  X1 = 15,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 78,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = 0,
  Z0 = 4,
  X1 = 4.6,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 78,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0.5,
  Z = 9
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
  X = -0.0078,
  Y = 0.0078,
  Z = -0.25
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 9.7,
  Y = 0.0078,
  Z = 7.1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11.4,
  Y = 0.0078,
  Z = 5.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11.1,
  Y = 0.0078,
  Z = 8.2
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
SetFieldBgmNo(5)
