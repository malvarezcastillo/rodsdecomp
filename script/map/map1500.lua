local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = -3.9
MapInfo.Camera.Z1 = -3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.8,
  Y0 = 0,
  Z0 = -12,
  X1 = -3.6,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 15,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = 0,
  Z0 = -3.8,
  X1 = -4,
  Y1 = 2,
  Z1 = -3.6,
  Action = 0,
  MapType = 15,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.6389,
  Y = 0.0078,
  Z = -10.1753
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.4685,
  Y = 0.0078,
  Z = -8.9436
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.3523,
  Y = 0.0078,
  Z = -7.0259
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.1338,
  Y = 0.5078,
  Z = -7.0237
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(6)
