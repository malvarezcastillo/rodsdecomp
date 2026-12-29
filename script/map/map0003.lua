local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -5.2,
  X1 = -5,
  Y1 = 2,
  Z1 = -5.4,
  Action = 0,
  MapType = 0,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.8,
  Y0 = -2,
  Z0 = -5,
  X1 = -4.6,
  Y1 = 2,
  Z1 = 5,
  Action = 0,
  MapType = 0,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 5.2,
  X1 = -5,
  Y1 = 2,
  Z1 = 5.4,
  Action = 0,
  MapType = 0,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -12,
  Y = 1.0078,
  Z = 0.1,
  Radius = 0.2,
  Action = 1,
  MapType = 8,
  MapNo = 5,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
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
  X = 0.3326,
  Y = 0.0078,
  Z = 0.7371
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 19.5686,
  Y = 0.0078,
  Z = 3.7012
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 2,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/geffen-town_00.lbn",
  X = -9.5818,
  Y = 1.0078,
  Z = 2.0846999999999998,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
