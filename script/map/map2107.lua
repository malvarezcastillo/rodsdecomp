local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.05
MapInfo.Camera.Z0 = 4.8
MapInfo.Camera.X1 = 5.05
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = -2,
  Z0 = 4.9,
  X1 = 5,
  Y1 = 2,
  Z1 = 4.7,
  Action = 0,
  MapType = 21,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2,
  Z0 = 5,
  X1 = -5.3,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 21,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2,
  Z0 = 5,
  X1 = 5.3,
  Y1 = 2,
  Z1 = 15,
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
  X = -1.9,
  Y = 0.0078,
  Z = 7.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 7.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.5,
  Y = 0.0078,
  Z = 11
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.5,
  Y = 0.0078,
  Z = 11
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -4.58,
    EfcPosY = 0.38,
    EfcPosZ = 10.17,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 4.58,
    EfcPosY = 0.38,
    EfcPosZ = 10.17,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
