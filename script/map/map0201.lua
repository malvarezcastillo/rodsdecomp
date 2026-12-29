local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 3.1
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = -3.1
MapInfo.Camera.Z1 = -7.9
local1 = 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.1,
  Y0 = -2,
  Z0 = -17.9,
  X1 = -3.3,
  Y1 = 2,
  Z1 = -16.4,
  Action = 0,
  MapType = 2,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.1,
  Y0 = -2,
  Z0 = -18,
  X1 = 3.3,
  Y1 = 2,
  Z1 = -15,
  Action = 0,
  MapType = 2,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.9,
  Y0 = -2,
  Z0 = -7.9,
  X1 = 1.1,
  Y1 = 2,
  Z1 = -7.7,
  Action = 0,
  MapType = 2,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.033,
  Y = 0.0078,
  Z = -18.3899,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 7,
  PosNo = 2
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
  X = 10.110000000000001,
  Y = 0.0078,
  Z = -3.5756
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 30,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0034a.lbn",
  X = 0.739,
  Y = 0.0078,
  Z = -16.3977
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
