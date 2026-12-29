local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -11.5
MapInfo.Camera.Z0 = -7
MapInfo.Camera.X1 = -4.5
MapInfo.Camera.Z1 = 2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.9,
  Y0 = -2,
  Z0 = 1,
  X1 = -2.6999999999999997,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 4,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11.5,
  Y0 = -2,
  Z0 = 2.6,
  X1 = -6,
  Y1 = 2,
  Z1 = 2.8000000000000003,
  Action = 0,
  MapType = 4,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8,
  Y = 0.3579,
  Z = -6.3,
  Radius = 0.2,
  Action = 1,
  MapType = 22,
  MapNo = 7,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 26,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_02.lbn",
  X = -8.627,
  Y = 0.0078,
  Z = 1.6465,
  Rot = 2
}
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 8.3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
if GetGameProgress() == 606 and CheckGameFlag(21) == false then
  RegistFieldStartScript("/script/event/evt_0610.lbn")
end
if GetGameProgress() == 801 then
  SetFieldBgmNo(8)
else
  SetFieldBgmNo(3)
end
