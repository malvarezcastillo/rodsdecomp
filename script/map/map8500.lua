local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 1.78,
  Y = 0,
  Z = 0.8,
  Radius = 0.2,
  Action = 1,
  MapType = 93,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.798828,
  Y = 0.007812,
  Z = -0.175049
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10.4,
  Y = 0.0078,
  Z = -11.6
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 0,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/quest/bar_00_jun.lbn",
  X = -1.1079,
  Y = 0.0078,
  Z = -0.35
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
