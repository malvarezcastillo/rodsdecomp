local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = 5
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.2,
  Y0 = -2,
  Z0 = 5,
  X1 = -5.4,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 0,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = -2,
  Z0 = 5.8,
  X1 = 5,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 0,
  MapNo = 4,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.2,
  Y0 = -2,
  Z0 = 5,
  X1 = 5.4,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 0,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 4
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
  ID = 40,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/geffen-town_02.lbn",
  X = -1.6912,
  Y = 1.0078,
  Z = 10.3826,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 304 then
  RegistFieldStartScript("/script/event/evt_0309.lbn")
end
if GetGameProgress() == 304 then
elseif GetGameProgress() == 505 then
  SetFieldBgmNo(13)
else
  SetFieldBgmNo(2)
end
