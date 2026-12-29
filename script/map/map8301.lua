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
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.624268,
  Y = 0.007812,
  Z = -1.031494,
  Radius = 0.2,
  Action = 1,
  MapType = 83,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.461914,
  Y = 0.0078,
  Z = -0.824951
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.831543,
  Y = 0.007812,
  Z = 0.458496
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 12,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub04/sub_0106a.lbn",
  X = -0.403564,
  Y = 0.007812,
  Z = -0.327148,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
