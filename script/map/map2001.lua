local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 1.95
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 5.65
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 1.9,
  Y0 = -2,
  Z0 = -9,
  X1 = 1.7,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 20,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.7,
  Y0 = -2,
  Z0 = -6,
  X1 = 5.9,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 20,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.7,
  Y0 = -2,
  Z0 = 2,
  X1 = 5.9,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 20,
  MapNo = 0,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.12,
  Y = 0,
  Z = 1.6157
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
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.8669,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.8669,
  Y = 0.0286,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.8669,
  Y = 0.0286,
  Z = 5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.2371,
  Y = 0.0286,
  Z = -5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.2371,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.2371,
  Y = 0.0286,
  Z = 2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.2371,
  Y = 0.0286,
  Z = 4
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
