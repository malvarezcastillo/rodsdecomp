local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 0
MapInfo.Camera.Z0 = 1
MapInfo.Camera.X1 = 7.55
MapInfo.Camera.Z1 = 13.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.6,
  Y0 = -2,
  Z0 = 1,
  X1 = 7.8,
  Y1 = 2,
  Z1 = 13.5,
  Action = 0,
  MapType = 18,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 13.6,
  X1 = 7.5,
  Y1 = 2,
  Z1 = 13.799999999999999,
  Action = 0,
  MapType = 18,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.02,
  Y = 0.028,
  Z = 6.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.05,
  Y = 0,
  Z = 6.9697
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
  X = 4.0774,
  Y = 0.0078,
  Z = 2.7937
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.1453,
  Y = 0.0078,
  Z = 4.9053
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.0774,
  Y = 0.0078,
  Z = 7.0234
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.1453,
  Y = 0.0078,
  Z = 9.5037
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.0774,
  Y = 0.0078,
  Z = 11.4412
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 10}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 6.8,
    EfcPosY = 0.38,
    EfcPosZ = 7,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 6.8,
    EfcPosY = 0.38,
    EfcPosZ = 8.26,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
