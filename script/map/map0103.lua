local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -18,
  Y0 = -2,
  Z0 = -6.2,
  X1 = -6,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 1,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -18,
  Y0 = -2,
  Z0 = 6.2,
  X1 = -6,
  Y1 = 2,
  Z1 = 6.4,
  Action = 0,
  MapType = 1,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -14.6,
  Y = 0.0078,
  Z = -0.8,
  Radius = 0.2,
  Action = 1,
  MapType = 11,
  MapNo = 2,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -13.6,
  Y = 0.0078,
  Z = -0.8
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0078,
  Y = 0.0078,
  Z = -0.25
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 5,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/morrocc-town_00.lbn",
  X = -11.2666,
  Y = 0.0078,
  Z = 2.8198,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 19,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/morrocc-town_13.lbn",
  X = -14.0259,
  Y = 0.0078,
  Z = -1.2864,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
