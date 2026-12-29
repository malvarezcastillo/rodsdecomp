local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -7.2
MapInfo.Camera.Z0 = -14.2
MapInfo.Camera.X1 = 1.2
MapInfo.Camera.Z1 = -5.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.2,
  Y0 = 0,
  Z0 = -14,
  X1 = -7.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 78,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 1.2,
  Y0 = 0,
  Z0 = -14,
  X1 = 1.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 78,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 3,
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
  X = -4.4,
  Y = 0.5078,
  Z = -9.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2,
  Y = 0.5078,
  Z = -8.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -3.7,
  Y = 0.5078,
  Z = -7.7
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
SetFieldBgmNo(5)
