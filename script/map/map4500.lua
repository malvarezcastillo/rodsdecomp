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
  X = 0.68,
  Y = 0,
  Z = 1.75,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
if GetGameProgress() >= 800 and CheckGameFlag(697) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 1.5849,
    Y = 0,
    Z = -0.178,
    Radius = 0.2,
    Action = 1,
    MapType = 45,
    MapNo = 1,
    PosNo = 0
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 2.01,
  Y = 0.0078,
  Z = -4.26
}
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.27199999999999996,
  Y = 0.0078,
  Z = 0.9445999999999999
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_pro_wShop.lbn",
  X = -0.7256,
  Y = 0.0078,
  Z = 0.5690999999999999,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 40,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_11.lbn",
  X = 0.864258,
  Y = 0.0078,
  Z = -0.750488,
  Rot = 0
}
if CheckGameFlag(1509) == true and CheckGameFlag(1512) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 7,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0072g.lbn",
    X = 0.660645,
    Y = 0.007812,
    Z = 0.693115,
    Rot = 2
  }
end
if CheckGameFlag(537) == true and CheckGameFlag(540) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 25,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0019k.lbn",
    X = -0.02832,
    Y = 0.0078,
    Z = 0.233643,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
