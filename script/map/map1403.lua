local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = -4.2
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = 4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = -4.1,
  X1 = -8.5,
  Y1 = 0.3,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = 0.3,
  Z0 = -4.1,
  X1 = -8,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = 4.1,
  X1 = -8,
  Y1 = 0.3,
  Z1 = 4.3,
  Action = 0,
  MapType = 14,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = 0.3,
  Z0 = 4.1,
  X1 = -5,
  Y1 = 2,
  Z1 = 4.3,
  Action = 0,
  MapType = 14,
  MapNo = 6,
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
  X = -10.0122,
  Y = 0.0078,
  Z = -0.5789
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.8181,
  Y = 0.0078,
  Z = 1.199
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.5471,
  Y = 0.5078,
  Z = -1.9753
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.0637,
  Y = 0.5078,
  Z = 0.9617
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(6)
