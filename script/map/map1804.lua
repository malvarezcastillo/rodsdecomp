local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -18
MapInfo.Camera.Z0 = 0.8
MapInfo.Camera.X1 = -7.45
MapInfo.Camera.Z1 = 13.55
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = 0.9,
  X1 = -9,
  Y1 = 2,
  Z1 = 0.7,
  Action = 0,
  MapType = 18,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.4,
  Y0 = -2,
  Z0 = 1,
  X1 = -7.2,
  Y1 = 2,
  Z1 = 13.5,
  Action = 0,
  MapType = 18,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -14,
  Y0 = -2,
  Z0 = 13.6,
  X1 = -12,
  Y1 = 2,
  Z1 = 13.799999999999999,
  Action = 0,
  MapType = 18,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 14,
  Y = 1,
  Z = -4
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
  X = -13.7744,
  Y = 0.0078,
  Z = 3.0405
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.0486,
  Y = 0.0078,
  Z = 3.0405
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -13.7744,
  Y = 0.0078,
  Z = 7.4033
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.0486,
  Y = 0.0078,
  Z = 7.4033
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.5542,
  Y = 0.0078,
  Z = -3.3384
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -14.91,
    EfcPosY = 0.38,
    EfcPosZ = 4.85,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -13.91,
    EfcPosY = 0.38,
    EfcPosZ = 4.85,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -8.2,
    EfcPosY = 0.38,
    EfcPosZ = 7,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -8.2,
    EfcPosY = 0.38,
    EfcPosZ = 8.26,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -13.45,
    EfcPosY = 0.38,
    EfcPosZ = 12.84,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -12.45,
    EfcPosY = 0.38,
    EfcPosZ = 12.84,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 6
SetFieldBgmNo(4)
