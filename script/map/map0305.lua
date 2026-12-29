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
  X0 = -10,
  Y0 = -2,
  Z0 = 9.9,
  X1 = -1,
  Y1 = 2,
  Z1 = 9.700000000000001,
  Action = 0,
  MapType = 3,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -5,
  Y = 0.0078,
  Z = 15.4,
  Radius = 0.2,
  Action = 1,
  MapType = 16,
  MapNo = 1,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -6,
  Y = 0.0078,
  Z = 15,
  Radius = 0.2,
  Action = 1,
  MapType = 2,
  MapNo = 4,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -5,
  Y = 0.0078,
  Z = 15
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = -2.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.8042,
  Y = 2.0078,
  Z = -12.2047
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 22,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/juno-town_10.lbn",
  X = -5.8833,
  Y = 0.0078,
  Z = 14.3057,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 601 and CheckGameFlag(18) == false then
  RegistFieldStartScript("/script/event/evt_0602.lbn")
end
SetFieldBgmNo(3)
