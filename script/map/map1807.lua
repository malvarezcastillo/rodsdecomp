local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 7.45
MapInfo.Camera.Z0 = 0.8
MapInfo.Camera.X1 = 18
MapInfo.Camera.Z1 = 9.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.5,
  Y0 = -2,
  Z0 = 0.9,
  X1 = 18,
  Y1 = 2,
  Z1 = 0.7,
  Action = 0,
  MapType = 18,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.4,
  Y0 = -2,
  Z0 = 1,
  X1 = 7.2,
  Y1 = 2,
  Z1 = 9.5,
  Action = 0,
  MapType = 18,
  MapNo = 6,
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
  X = 11.7502,
  Y = 0.0078,
  Z = 2.845
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.7581,
  Y = 0.0078,
  Z = 2.845
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11.7502,
  Y = 0.0078,
  Z = 7.4507
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.7581,
  Y = 0.0078,
  Z = 7.4507
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 10}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 13.5,
    EfcPosY = 0.38,
    EfcPosZ = 6.22,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 14.5,
    EfcPosY = 0.38,
    EfcPosZ = 6.22,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 10.1,
    EfcPosY = 0.38,
    EfcPosZ = 1.71,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 11.1,
    EfcPosY = 0.38,
    EfcPosZ = 1.71,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 4
SetFieldBgmNo(4)
