local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 6.9
MapInfo.Camera.Z0 = -8.3
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 2.6
local1 = 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 15.9,
  Y = 0.0078,
  Z = -2.55,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 7,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 13.55,
  Y = 0.0078,
  Z = -3.2,
  Radius = 0.2,
  Action = 1,
  MapType = 46,
  MapNo = 0,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9.2,
  Y0 = -2,
  Z0 = -8.1,
  X1 = 11.2,
  Y1 = 2,
  Z1 = -8.3,
  Action = 0,
  MapType = 2,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.9,
  Y0 = -2,
  Z0 = -2,
  X1 = 6.7,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 2,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9.7,
  Y0 = -2,
  Z0 = 2.6,
  X1 = 10.9,
  Y1 = 2,
  Z1 = 2.8,
  Action = 0,
  MapType = 2,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.3679,
  Y = 0.0078,
  Z = 0.6309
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
  X = 10.110000000000001,
  Y = 0.0078,
  Z = -3.5756
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 2,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0001a.lbn",
  X = 12.7131,
  Y = 0.0078,
  Z = -3.3457
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
