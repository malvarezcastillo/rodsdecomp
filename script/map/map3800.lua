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
  X = 0.68,
  Y = 0,
  Z = 1.75,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -2.3,
  Y = 0.0078,
  Z = -2.22
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_gef_wShop.lbn",
  X = -0.7256,
  Y = 0.0078,
  Z = 0.5690999999999999,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0009g.lbn",
  X = 0.7463,
  Y = 0.0078,
  Z = -0.4819,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
