local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.95
MapInfo.Camera.Z0 = 2.3
MapInfo.Camera.X1 = 9
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2,
  Z0 = 2.4,
  X1 = 9,
  Y1 = 2,
  Z1 = 2.1999999999999997,
  Action = 0,
  MapType = 30,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = 2.5,
  X1 = 3.6999999999999997,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 30,
  MapNo = 7,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.4885,
  Y = 0.0078,
  Z = 6.001
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.0828,
  Y = 0.0078,
  Z = 5.719
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.9209,
  Y = 0.0078,
  Z = 3.5571
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 58}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 54}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 15
SetFieldBgmNo(7)
