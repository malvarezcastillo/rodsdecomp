local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.15
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = 3.15
MapInfo.Camera.Z1 = 2.75
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 11,
  MapNo = 7,
  PosNo = 2
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 2.8,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 11,
  MapNo = 6,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = -3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 6,
  PosNo = 4
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = 3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 2,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -1,
  Y = 0.0078,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1,
  Y = 0.0078,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1,
  Y = 0.0078,
  Z = 1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1,
  Y = 0.0078,
  Z = 1
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
SetFieldBgmNo(5)
