local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.1
MapInfo.Camera.Z0 = 2
MapInfo.Camera.X1 = 9.1
MapInfo.Camera.Z1 = 10.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = 2,
  X1 = -3.4,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 29,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9.2,
  Y0 = -2,
  Z0 = 2,
  X1 = 9.4,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 29,
  MapNo = 10,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2,
  Y0 = -2,
  Z0 = 10.2,
  X1 = 8,
  Y1 = 2,
  Z1 = 10.4,
  Action = 0,
  MapType = 29,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 0,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 2.1545,
  Y = 0.0078,
  Z = 6.071
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.8804,
  Y = 0.0078,
  Z = 9.2668
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.3843,
  Y = 0.0078,
  Z = 5.6951
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 12}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
