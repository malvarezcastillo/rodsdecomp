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
  MapType = 93,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 8.22,
  Y = 0.0078,
  Z = 11.8
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_jun_iShop.lbn",
  X = -0.1033,
  Y = 0.0078,
  Z = -0.8826
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 13,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0014d.lbn",
  X = -0.8483,
  Y = 0.0078,
  Z = 0.1313,
  Rot = 1
}
if CheckGameFlag(692) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 25,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0080a.lbn",
    X = 0.44043,
    Y = 0.0078,
    Z = -0.510498,
    Rot = 0
  }
end
if CheckGameFlag(1509) == true and CheckGameFlag(1514) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 41,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0072i.lbn",
    X = 0.875,
    Y = 0.007812,
    Z = -0.077637,
    Rot = 2
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
