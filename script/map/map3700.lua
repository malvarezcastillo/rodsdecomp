local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.67,
  Y = 0,
  Z = 1.02,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 1.1
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -6.65,
  Y = 1.0078,
  Z = 7.75
}
MapInfo.PosNum = local1
local1 = 0
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_gef_iShop.lbn",
  X = -0.031200000000000006,
  Y = 0.0078,
  Z = -0.7653000000000001
}
if CheckGameFlag(684) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 13,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0021a.lbn",
    X = -0.8193,
    Y = 0.00781,
    Z = 0.07617,
    Rot = 1
  }
end
if CheckGameFlag(1238) == true and CheckGameFlag(1239) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065e.lbn",
    X = -0.4,
    Y = 0.0078,
    Z = -0.05
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 42,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/mes_tower_npc3.lbn",
  X = 0.709,
  Y = 0.0078,
  Z = -0.5129,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 505 then
  RegistFieldStartScript("/script/event/evt_0503.lbn")
end
SetFieldBgmNo(2)
