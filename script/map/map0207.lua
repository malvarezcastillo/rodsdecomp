local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -5.1
MapInfo.Camera.Z0 = 2.7
MapInfo.Camera.X1 = 5.1
MapInfo.Camera.Z1 = 25
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2,
  Z0 = 7,
  X1 = 5.3,
  Y1 = 2.5,
  Z1 = 9,
  Action = 0,
  MapType = 2,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2,
  Z0 = 7,
  X1 = -5.3,
  Y1 = 2.5,
  Z1 = 9,
  Action = 0,
  MapType = 2,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 1,
  Y0 = -2,
  Z0 = 2.9,
  X1 = -0.9,
  Y1 = 2.5,
  Z1 = 2.7,
  Action = 0,
  MapType = 2,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.044,
  Y = 0.0078,
  Z = 16.34,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 7,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.05,
  Y = 0.0078,
  Z = 15.83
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
  ID = 18,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_kafra.lbn",
  X = 0.735,
  Y = 0.0078,
  Z = 14.68,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 57,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  ScriptName = "/script/sub01/sub_0036a.lbn",
  X = 0.2461,
  Y = 0.0078,
  Z = 7.3584,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 200 and CheckGameFlag(2) == false then
  RegistFieldStartScript("/script/event/evt_0200.lbn")
end
SetFieldBgmNo(2)
