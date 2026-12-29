local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.05
MapInfo.Camera.Z0 = -6.2
MapInfo.Camera.X1 = 6.05
MapInfo.Camera.Z1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -6.1,
  X1 = 6,
  Y1 = 2,
  Z1 = -6.3,
  Action = 0,
  MapType = 26,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = -6,
  X1 = -0.30000000000000004,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 26,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.1,
  Y0 = -2,
  Z0 = -6,
  X1 = 6.3,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 26,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 0.1,
  X1 = 6,
  Y1 = 2,
  Z1 = 0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 10,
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
  X = 1.7529,
  Y = 0.0078,
  Z = -3.2219
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.2908,
  Y = 0.0078,
  Z = -3.2219
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
