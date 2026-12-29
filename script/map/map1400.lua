local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = -4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.9,
  Y0 = -2,
  Z0 = -11,
  X1 = -3.7,
  Y1 = 0.2,
  Z1 = -8.1,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.9,
  Y0 = 0.3,
  Z0 = -8,
  X1 = -3.7,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = -3.9,
  X1 = -8.5,
  Y1 = 0.2,
  Z1 = -3.7,
  Action = 0,
  MapType = 14,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = 0.3,
  Z0 = -3.9,
  X1 = -8,
  Y1 = 2,
  Z1 = -3.7,
  Action = 0,
  MapType = 14,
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
  X = -9.0408,
  Y = 0.0078,
  Z = -6.0437
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0676,
  Y = 0.0078,
  Z = -8.2788
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.875,
  Y = 0.0078,
  Z = -9.7822
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.6541,
  Y = 0.5078,
  Z = -6.3813
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(6)
