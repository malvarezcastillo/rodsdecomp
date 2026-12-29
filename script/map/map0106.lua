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
  Z0 = 5.8,
  X1 = -6,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 1,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.8,
  Y0 = -2,
  Z0 = 6,
  X1 = -7.6,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 1,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8.75,
  Y = 0.0078,
  Z = 12.02,
  Radius = 0.2,
  Action = 1,
  MapType = 41,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -10,
  Y = 1,
  Z = 10
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.3679,
  Y = 0.0078,
  Z = 0.6309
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
  ScriptName = "/script/sub00/sub_0013a.lbn",
  X = -9.0422,
  Y = 0.0078,
  Z = 10.5759
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
