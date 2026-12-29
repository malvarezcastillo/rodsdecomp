local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.2,
  Y0 = -2,
  Z0 = -15,
  X1 = -5.4,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 0,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = -2,
  Z0 = -4.8,
  X1 = 5,
  Y1 = 2,
  Z1 = -4.6,
  Action = 0,
  MapType = 0,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.2,
  Y0 = -2,
  Z0 = -15,
  X1 = 5.4,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 0,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.0359,
  Y = 1.0078,
  Z = -11.6382,
  Radius = 0.2,
  Action = 1,
  MapType = 12,
  MapNo = 2,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1.0078,
  Z = -11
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
  X = -3.0244,
  Y = 0.0078,
  Z = 9.8992
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 19,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/geffen-town_10.lbn",
  X = -0.4641,
  Y = 1.0078,
  Z = -10.7539,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 50,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 3.492676,
  Y = 1.007812,
  Z = -11.05835,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 300 and CheckGameFlag(6) == false then
  RegistFieldStartScript("/script/event/evt_0300.lbn")
elseif GetGameProgress() == 505 and CheckGameFlag(23) == false then
  RegistFieldStartScript("/script/event/evt_0502.lbn")
end
SetFieldBgmNo(2)
