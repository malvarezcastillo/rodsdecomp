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
  X = 0,
  Y = 0.0078,
  Z = 1.4,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.2883,
  Y = 0.0078,
  Z = 0.8596
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 39,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_tko.lbn",
  X = 0.1,
  Y = 0.0078,
  Z = -0.8,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 42,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0087a.lbn",
  X = -0.291,
  Y = 0.00781,
  Z = 0.0312,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 84,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0076a.lbn",
  X = 0.59,
  Y = 0.00781,
  Z = -0.3,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 89,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub02/sub_0050a.lbn",
  X = -0.544678,
  Y = 0.00781,
  Z = 0.274658,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
