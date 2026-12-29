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
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -2.21,
  Y = 0.0078,
  Z = -4.01
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_pro_iShop.lbn",
  X = -0.1033,
  Y = 0.0078,
  Z = -0.8826
}
if CheckGameFlag(756) == true and CheckGameFlag(759) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 41,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036h.lbn",
    X = 0.6613,
    Y = 0.0078,
    Z = -0.0175,
    Rot = 0
  }
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 59,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036k.lbn",
    X = 0.7613,
    Y = 0.0078,
    Z = 0.0825,
    Rot = 0
  }
end
if CheckGameFlag(441) == true and CheckGameFlag(445) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 17,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0009i.lbn",
    X = 0.736,
    Y = 0.0078,
    Z = -0.0427,
    Rot = 0
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 10,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0047g.lbn",
  X = -0.76,
  Y = 0.0078,
  Z = 0.2143,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
