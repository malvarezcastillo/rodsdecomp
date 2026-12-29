local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -4.9
MapInfo.Camera.Z0 = 20
MapInfo.Camera.X1 = -20
MapInfo.Camera.Z1 = 2.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10.8,
  Y0 = -2,
  Z0 = 2.4,
  X1 = -9.7,
  Y1 = 2,
  Z1 = 2.2,
  Action = 0,
  MapType = 2,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2,
  Z0 = 7,
  X1 = -4.7,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 2,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -10.39,
  Y = 0.0078,
  Z = 11.25,
  Radius = 0.2,
  Action = 1,
  MapType = 47,
  MapNo = 0,
  PosNo = 1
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
  X = 1.38,
  Y = 0.0078,
  Z = 0.28
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 9,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_02.lbn",
  X = -7.6396,
  Y = 0.0078,
  Z = 8.5454
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
