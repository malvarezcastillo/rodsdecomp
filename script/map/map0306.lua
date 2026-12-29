local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 4
MapInfo.Camera.Z0 = 7
MapInfo.Camera.X1 = 21
MapInfo.Camera.Z1 = 17
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = 7,
  X1 = 3.6999999999999997,
  Y1 = 2,
  Z1 = 11,
  Action = 0,
  MapType = 3,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8.22,
  Y = 0.0078,
  Z = 11.2,
  Radius = 0.2,
  Action = 1,
  MapType = 48,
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
  X = 0.3326,
  Y = 0.0078,
  Z = 0.7371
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
  ID = 4,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/juno-town_03.lbn",
  X = 10.0681,
  Y = 0.0078,
  Z = 12.5925,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 9,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 8.573,
  Y = 0.0078,
  Z = 11.533,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 30,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 7.7878,
  Y = 0.0078,
  Z = 13.279
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
