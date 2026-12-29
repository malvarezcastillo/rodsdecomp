local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4.95
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 5.05
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -5.1,
  X1 = 15,
  Y1 = 2,
  Z1 = -5.3,
  Action = 0,
  MapType = 21,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2,
  Z0 = -5,
  X1 = 4.7,
  Y1 = 2,
  Z1 = 5,
  Action = 0,
  MapType = 21,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = 5.1,
  X1 = 15,
  Y1 = 2,
  Z1 = 5.3,
  Action = 0,
  MapType = 21,
  MapNo = 8,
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
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 7.9,
  Y = 0.0078,
  Z = 1.9
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 12,
  Y = 0.0078,
  Z = -1.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.9,
  Y = 0.0078,
  Z = -1.9
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.0078,
  Z = 1.6
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 10.24,
    EfcPosY = 0.38,
    EfcPosZ = 4.47,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 10.24,
    EfcPosY = 0.38,
    EfcPosZ = -4.47,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
