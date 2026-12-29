local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.05
MapInfo.Camera.Z0 = -6.2
MapInfo.Camera.X1 = 0.05
MapInfo.Camera.Z1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -6.1,
  X1 = 0,
  Y1 = 2,
  Z1 = -6.3,
  Action = 0,
  MapType = 26,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.1,
  Y0 = -2,
  Z0 = -6,
  X1 = -6.3,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 26,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = -6,
  X1 = 0.30000000000000004,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 26,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = 0.1,
  X1 = 0,
  Y1 = 2,
  Z1 = 0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 9,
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
  X = -4.991,
  Y = 0.0078,
  Z = -1.8384
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -3.0171,
  Y = 0.0078,
  Z = -3.2483
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.9729,
  Y = 0.0078,
  Z = -1.8384
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 12
SetFieldBgmNo(8)
