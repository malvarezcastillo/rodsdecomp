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
  X = 0.78,
  Y = 0,
  Z = 0.86,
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
  ID = 5,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_mer.lbn",
  X = -0.481,
  Y = 0.0078,
  Z = -0.5952,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 79,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0048a.lbn",
  X = 0.779541,
  Y = 0.0078,
  Z = -0.240967,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 25,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0075a.lbn",
  X = -0.9,
  Y = 0.0078,
  Z = 0.25,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 85,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0086a.lbn",
  X = 0.455566,
  Y = 0.0078,
  Z = -0.508789,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
