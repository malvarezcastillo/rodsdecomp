local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 6.4
MapInfo.Camera.Z0 = -6.8
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 6.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.3,
  Y0 = -2,
  Z0 = -6.5,
  X1 = 6.1,
  Y1 = 2,
  Z1 = 6.5,
  Action = 0,
  MapType = 10,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2,
  Z0 = -6.7,
  X1 = 20,
  Y1 = 2,
  Z1 = -6.9,
  Action = 0,
  MapType = 10,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2,
  Z0 = 6.7,
  X1 = 20,
  Y1 = 2,
  Z1 = 6.9,
  Action = 0,
  MapType = 10,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 13,
  Y = 0.2,
  Z = 2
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
  X = 8.3298,
  Y = 0.0078,
  Z = -3.4089
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0479,
  Y = 0.0078,
  Z = -0.6831
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0479,
  Y = 0.0078,
  Z = 3.3586
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.4995,
  Y = 0.0078,
  Z = 3.3586
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 1
SetFieldBgmNo(5)
