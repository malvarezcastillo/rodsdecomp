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
  X0 = -5.8,
  Y0 = -2,
  Z0 = -18,
  X1 = -5.6,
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
  X0 = -18,
  Y0 = -2,
  Z0 = -5.8,
  X1 = -6,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 1,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -10.4,
  Y = 0.0078,
  Z = -11.9,
  Radius = 0.2,
  Action = 1,
  MapType = 42,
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
  X = 1.38,
  Y = 0.0078,
  Z = 0.28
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
  ID = 9,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0011a.lbn",
  X = -7.811,
  Y = 0.0078,
  Z = -10.811,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
