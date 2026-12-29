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
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = -4.8
MapInfo.Camera.Z1 = 4.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = 0,
  Z0 = -6.2,
  X1 = -5,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 78,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = 0,
  Z0 = 4.2,
  X1 = -5,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 78,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.8,
  Y0 = 0,
  Z0 = -6,
  X1 = -4.6,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 78,
  MapNo = 5,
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
  X = -9,
  Y = 0.0078,
  Z = -2.8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.2,
  Y = 0.0078,
  Z = -2.4
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.6,
  Y = 0.0078,
  Z = -1.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.5,
  Y = 0.0078,
  Z = -1.2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6,
  Y = 0.0078,
  Z = 2
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 6
MapInfo.PopTime = 3
SetFieldBgmNo(5)
