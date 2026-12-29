local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -12.5
MapInfo.Camera.Z0 = 2.5
MapInfo.Camera.X1 = -6
MapInfo.Camera.Z1 = 11
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12.5,
  Y0 = -2,
  Z0 = 2.4,
  X1 = -6,
  Y1 = 2,
  Z1 = 2.1999999999999997,
  Action = 0,
  MapType = 4,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.9,
  Y0 = -2,
  Z0 = 2.5,
  X1 = -5.7,
  Y1 = 2,
  Z1 = 11,
  Action = 0,
  MapType = 4,
  MapNo = 4,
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
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 10,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = -11.5435,
  Y = 0.0078,
  Z = 3.853,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 3,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = -10.213,
  Y = 0.0078,
  Z = 6.2751,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
