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
  X0 = 5.8,
  Y0 = -2,
  Z0 = -18,
  X1 = 5.6,
  Y1 = 2,
  Z1 = -7,
  Action = 0,
  MapType = 1,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = -6.8,
  X1 = 18,
  Y1 = 2,
  Z1 = -6.6,
  Action = 0,
  MapType = 1,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 7.25,
  Y = 0.0078,
  Z = -11.5,
  Radius = 0.2,
  Action = 1,
  MapType = 39,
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
  X = 0.8716,
  Y = 0.0078,
  Z = 0.6838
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
  ID = 16,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/morrocc-town_02.lbn",
  X = 10.8914,
  Y = 0.0078,
  Z = -8.4539,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 30,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0038a.lbn",
  X = 9.456,
  Y = 0.0078,
  Z = -12.419
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
