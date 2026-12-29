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
  X = 1.78,
  Y = 0,
  Z = 0.8,
  Radius = 0.2,
  Action = 1,
  MapType = 91,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.783936,
  Y = 0.007812,
  Z = -0.188477
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10.4,
  Y = 0.0078,
  Z = -11.6
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 0,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/quest/bar_00_mor.lbn",
  X = -1.1079,
  Y = 0.0078,
  Z = -0.35
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 84,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/mes_tower_npc.lbn",
  X = 0,
  Y = 0.0078,
  Z = 0.2,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 16,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0004g.lbn",
  X = 1.2,
  Y = 0.0078,
  Z = -0.561,
  Rot = 0
}
if CheckGameFlag(445) == true and CheckGameFlag(444) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 40,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0009h.lbn",
    X = 0.41000000000000003,
    Y = 0.0078,
    Z = -0.6679999999999999,
    Rot = 2
  }
end
if GetGameProgress() >= 901 and CheckGameFlag(1105) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 12,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0058a.lbn",
    X = -0.3,
    Y = 0.0078,
    Z = -1.1,
    Rot = 1
  }
end
if CheckGameFlag(1237) == true and CheckGameFlag(1238) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065d.lbn",
    X = 0.14086,
    Y = 0.0078,
    Z = -0.57324
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(1428) == true and CheckGameFlag(1431) == false and SearchPartyMember(3) == true then
  RegistFieldStartScript("/script/sub02/sub_0068g.lbn")
end
SetFieldBgmNo(2)
