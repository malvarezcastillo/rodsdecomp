local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.85
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.5,
  Y0 = -2.5,
  Z0 = 3.8,
  X1 = 12,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 25,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.5999999999999996,
  Y0 = -2.5,
  Z0 = 4.5,
  X1 = 3.8,
  Y1 = 2,
  Z1 = 7.5,
  Action = 0,
  MapType = 25,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2.5,
  Z0 = 9.5,
  X1 = 3.8,
  Y1 = 2,
  Z1 = 11.5,
  Action = 0,
  MapType = 25,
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.4751,
  Y = 0.0078,
  Z = 5.3354
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.0129,
  Y = 0.0078,
  Z = 5.3354
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.4424,
  Y = 0.0078,
  Z = 7.2349
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.3108,
  Y = 0.0078,
  Z = 10.5974
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
