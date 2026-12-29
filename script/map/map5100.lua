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
  X = 1.14,
  Y = 0,
  Z = 1.13,
  Radius = 0.2,
  Action = 1,
  MapType = 94,
  MapNo = 0,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.04,
  Y = 0.31,
  Z = 0.35,
  Radius = 0.2,
  Action = 1,
  MapType = 51,
  MapNo = 1,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.27,
  Y = 0.0078,
  Z = 0.68
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0359,
  Y = 0.0078,
  Z = 1.0341
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 1,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_lig_hotel.lbn",
  X = -0.05,
  Y = 0.0078,
  Z = -0.14379999999999998,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 40,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_09.lbn",
  X = 0.7959,
  Y = 0.0078,
  Z = -0.2378,
  Rot = 0
}
if CheckGameFlag(529) == true and CheckGameFlag(531) == true and CheckGameFlag(533) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 31,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0018d.lbn",
    X = 1.204346,
    Y = 0.0078,
    Z = 0.309814,
    Rot = 0
  }
end
if CheckGameFlag(1886) == true and CheckGameFlag(1887) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 61,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0094d.lbn",
    X = -0.11,
    Y = 0.0078,
    Z = 1.4
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
