local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = 3.8
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2,
  Y0 = -2,
  Z0 = 3.9,
  X1 = 3.5,
  Y1 = 2,
  Z1 = 3.7,
  Action = 0,
  MapType = 14,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.3,
  Y0 = 0.3,
  Z0 = 7,
  X1 = 4.1,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 14,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.3,
  Y0 = -2,
  Z0 = 10,
  X1 = -4.1,
  Y1 = 2,
  Z1 = 8,
  Action = 0,
  MapType = 14,
  MapNo = 6,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -1.3184,
  Y = 1.0076,
  Z = 5.3142
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.7327,
  Y = 1.0076,
  Z = 6.2246
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.4629,
  Y = 0.5078,
  Z = 7.9976
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.699,
  Y = 0.5078,
  Z = 7.9976
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(6)
