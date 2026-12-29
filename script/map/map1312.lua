local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = 5.7
MapInfo.Camera.X1 = -5.8
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = 5.8,
  X1 = -6,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 13,
  MapNo = 8,
  PosNo = -1
}
if GetGameProgress() >= 404 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.5376,
    Y = 0.0078,
    Z = 11.0703,
    Radius = 0.2,
    Action = 1,
    MapType = 10,
    MapNo = 2,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11.3,
  Y = 0.5078,
  Z = -11.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 16.5,
  Y = 0.0078,
  Z = -16.75
}
MapInfo.PosNum = local1
if CheckGameFlag(828) == true and CheckGameFlag(829) == false then
  RegistFieldStartScript("/script/sub01/sub_0044h.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 0
if GetGameProgress() < 404 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 34,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/pro0200_18.lbn",
    X = -8.3376,
    Y = 0.0078,
    Z = 11.2703,
    Rot = 2
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(5)
