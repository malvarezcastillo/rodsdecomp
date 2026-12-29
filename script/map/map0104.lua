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
  X0 = -6,
  Y0 = -2,
  Z0 = -7.2,
  X1 = 6,
  Y1 = 2,
  Z1 = -7.4,
  Action = 0,
  MapType = 1,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = 6.2,
  X1 = 6,
  Y1 = 2,
  Z1 = 6.4,
  Action = 0,
  MapType = 1,
  MapNo = 7,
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
  ID = 3,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0014a.lbn",
  X = -2.0576,
  Y = -0.4548,
  Z = 2.1665,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
