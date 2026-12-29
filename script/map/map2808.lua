local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -19
MapInfo.Camera.Z0 = 6.7
MapInfo.Camera.X1 = -5.4
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -16,
  Y0 = -2,
  Z0 = 6.8,
  X1 = -11,
  Y1 = 2,
  Z1 = 6.6,
  Action = 0,
  MapType = 28,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.3,
  Y0 = -2,
  Z0 = 10,
  X1 = -5.1,
  Y1 = 2,
  Z1 = 16,
  Action = 0,
  MapType = 28,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -14,
  Y = 0,
  Z = 14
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
  X = -13.7073,
  Y = 0.0078,
  Z = 8.3774
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -16.0571,
  Y = 0.0078,
  Z = 12.0432
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -12.2131,
  Y = 0.0078,
  Z = 13.2371
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -16.0952,
  Y = 0.0078,
  Z = 14.25
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.1106,
  Y = 0.0078,
  Z = 14.3855
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
