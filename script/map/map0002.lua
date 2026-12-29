local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = -2,
  Z0 = -15,
  X1 = 4.6,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 0,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -4.8,
  X1 = 15,
  Y1 = 2,
  Z1 = -4.6,
  Action = 0,
  MapType = 0,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 7.3,
  Y = 1.0078,
  Z = -7.8,
  Radius = 0.2,
  Action = 1,
  MapType = 36,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.8611,
  Y = 0.0078,
  Z = 0.8679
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
SetFieldBgmNo(2)
