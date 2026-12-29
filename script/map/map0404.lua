local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -6
MapInfo.Camera.Z0 = 2.5
MapInfo.Camera.X1 = 2
MapInfo.Camera.Z1 = 11
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 2.4,
  X1 = 2,
  Y1 = 2,
  Z1 = 2.1999999999999997,
  Action = 0,
  MapType = 4,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.1,
  Y0 = -2,
  Z0 = 2.5,
  X1 = -6.3,
  Y1 = 2,
  Z1 = 11,
  Action = 0,
  MapType = 4,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -3.57,
  Y = 0.0078,
  Z = 4.2,
  Radius = 0.2,
  Action = 1,
  MapType = 51,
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
  X = 0.8716,
  Y = 0.0078,
  Z = 0.6838
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 1,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_00.lbn",
  X = 1.2424,
  Y = 0.0078,
  Z = 7.1335,
  Rot = 3
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 30,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = -2.1675,
  Y = 0.0078,
  Z = 5.4346,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
