local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.2
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 5.2
MapInfo.Camera.Z1 = 14.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = 0,
  Z0 = 3.8,
  X1 = 5,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 78,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.2,
  Y0 = 0,
  Z0 = 4,
  X1 = -5.4,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 78,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.2,
  Y0 = 0,
  Z0 = 4,
  X1 = 5.4,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 78,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0.5,
  Z = 9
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
  X = -2,
  Y = 0.0078,
  Z = 6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2,
  Y = 0.0078,
  Z = 8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 8
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 5
MapInfo.PopTime = 4
SetFieldBgmNo(5)
