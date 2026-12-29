local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -15.2
MapInfo.Camera.Z0 = -14.2
MapInfo.Camera.X1 = -6.8
MapInfo.Camera.Z1 = -5.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = 0,
  Z0 = -5.8,
  X1 = -7,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 78,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.8,
  Y0 = 0,
  Z0 = -14,
  X1 = -6.6,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 78,
  MapNo = 1,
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
  X = -10,
  Y = 0.5078,
  Z = -9.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.8,
  Y = 0.5078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.6,
  Y = 0.5078,
  Z = -8.9
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
SetFieldBgmNo(5)
