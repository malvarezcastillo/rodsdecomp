local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -4
MapInfo.Camera.X1 = 5.5
MapInfo.Camera.Z1 = 2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2,
  Y0 = -2,
  Z0 = -4.1,
  X1 = 3.5,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 4,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.1,
  Y0 = -2,
  Z0 = 1,
  X1 = -3.3000000000000003,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 4,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 2.6,
  X1 = 5.5,
  Y1 = 2,
  Z1 = 2.8000000000000003,
  Action = 0,
  MapType = 4,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 4.7,
  Y = 0.3579,
  Z = -2,
  Radius = 0.2,
  Action = 1,
  MapType = 4,
  MapNo = 5,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.1,
  Y = 0.0078,
  Z = 1,
  Radius = 0.2,
  Action = 1,
  MapType = 53,
  MapNo = 0,
  PosNo = 2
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
  X = 8.8,
  Y = 0.0078,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.3268,
  Y = 0.0078,
  Z = 1.2886
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 41,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_01.lbn",
  X = 2.5022,
  Y = 0.0078,
  Z = -2.282,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 801 then
  RegistFieldStartScript("/script/event/evt_0801.lbn")
end
SetFieldBgmNo(3)
