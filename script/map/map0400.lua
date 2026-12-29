local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -2
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 3.5
MapInfo.Camera.Z1 = -4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2,
  Y0 = -2,
  Z0 = -3.9,
  X1 = 3.5,
  Y1 = 2,
  Z1 = -3.6999999999999997,
  Action = 0,
  MapType = 4,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.9,
  Y = 0.3578,
  Z = -11.3,
  Radius = 0.2,
  Action = 1,
  MapType = 16,
  MapNo = 6,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.8,
  Y = 0.0078,
  Z = -10.8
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
  X = -10.7961,
  Y = 0.0078,
  Z = 12.0913
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 20,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_12.lbn",
  X = 0.3208,
  Y = 0.0078,
  Z = -10.4595,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 605 then
  RegistFieldStartScript("/script/event/evt_0609.lbn")
elseif GetGameProgress() == 800 then
  RegistFieldStartScript("/script/event/evt_0800.lbn")
end
SetFieldBgmNo(3)
