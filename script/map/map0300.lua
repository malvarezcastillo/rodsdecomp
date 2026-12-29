local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -16
MapInfo.Camera.Z0 = -19
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = -7
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2,
  Z0 = -6.9,
  X1 = -3,
  Y1 = 2,
  Z1 = -6.7,
  Action = 0,
  MapType = 3,
  MapNo = 1,
  PosNo = -1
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
  X = 3,
  Y = 1,
  Z = 3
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
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/juno-town_04.lbn",
  X = -3.1846,
  Y = 0.0078,
  Z = -10.5664,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 51,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = -6.1591,
  Y = 0.0078,
  Z = -12.67,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
