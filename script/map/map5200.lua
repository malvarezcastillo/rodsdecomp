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
  MapType = 94,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 12.1,
  Y = 1.0078,
  Z = -7.3
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_lig_iShop.lbn",
  X = -0.1033,
  Y = 0.0078,
  Z = -0.8826
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 28,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_10.lbn",
  X = 0.3142,
  Y = 0.0078,
  Z = -0.0686
}
if CheckGameFlag(1929) == true and CheckGameFlag(1930) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 56,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0032a0.lbn",
    X = -0.5,
    Y = 0.0078,
    Z = -0.2
  }
end
if CheckGameFlag(529) == true and CheckGameFlag(531) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 10,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0018f.lbn",
    X = -0.61792,
    Y = 0.0078,
    Z = 0.164307,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
