local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.5
MapInfo.Camera.Z0 = -3.5
MapInfo.Camera.X1 = 3.5
MapInfo.Camera.Z1 = 3.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 79,
  MapNo = 6,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = 3.2,
  X1 = -0.5,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 79,
  MapNo = 9,
  PosNo = 4
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.5,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 79,
  MapNo = 8,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 1,
  Z = 1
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
  X = -0.75,
  Y = 0.0078,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -3
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 0.3733,
  Y = 0.0078,
  Z = -2.2656
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 19}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 5
SetFieldBgmNo(6)
