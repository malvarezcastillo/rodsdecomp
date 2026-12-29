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
  X = -0.532,
  Y = 0.0078,
  Z = 1.238,
  Radius = 0.2,
  Action = 1,
  MapType = 49,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1.3888,
  Y = 0.0078,
  Z = -0.021999999999999992
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 51,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub04/sub_0107a.lbn",
  X = -0.348877,
  Y = 0.007812,
  Z = -0.064941,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
