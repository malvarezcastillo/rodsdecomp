local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.05
MapInfo.Camera.Z0 = 2.8
MapInfo.Camera.X1 = 3.05
MapInfo.Camera.Z1 = 11.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.1,
  Y0 = -2,
  Z0 = 15,
  X1 = -3.2,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.1,
  Y0 = -2,
  Z0 = 15,
  X1 = 3.2,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 2.9,
  X1 = 15,
  Y1 = 2,
  Z1 = 2.8,
  Action = 0,
  MapType = 17,
  MapNo = 4,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 0.394,
  Y = 0.5078,
  Z = 6.9807
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
SetFieldBgmNo(6)
