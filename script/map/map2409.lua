local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -8
MapInfo.Camera.Z0 = 4.3
MapInfo.Camera.X1 = -0.5
MapInfo.Camera.Z1 = 14
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8,
  Y0 = -2.5,
  Z0 = 4.4,
  X1 = -3.5,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 24,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.4,
  Y0 = -2.5,
  Z0 = 9,
  X1 = -0.2,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 24,
  MapNo = 11,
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
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.0332,
  Y = -0.2422,
  Z = 9.6924
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.0071,
  Y = -0.2422,
  Z = 6.4026
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.4104,
  Y = 0.0078,
  Z = 5.8042
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 46}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 52}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
