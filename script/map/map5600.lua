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
  X = 0.88,
  Y = 0,
  Z = 0.96,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.4,
  Y = 0.0078,
  Z = 0.25
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 25,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_arc.lbn",
  X = 0.25,
  Y = 0.0078,
  Z = -1.05,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0085a.lbn",
  X = -0.47168,
  Y = 0.00781,
  Z = -0.053711,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 81,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0074a.lbn",
  X = 1.001221,
  Y = 0.00781,
  Z = -0.396484,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 82,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0043a.lbn",
  X = -0.172363,
  Y = 0.007812,
  Z = -0.294922,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
