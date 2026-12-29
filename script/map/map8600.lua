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
  MapType = 94,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.789307,
  Y = 0.007812,
  Z = -0.148926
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
  ScriptName = "/script/quest/bar_00_lig.lbn",
  X = -1.1079,
  Y = 0.0078,
  Z = -0.35
}
if GetGameProgress() >= 801 and CheckGameFlag(1930) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 95,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub01/sub_0032c0.lbn",
    X = -0.25,
    Y = 0.0078,
    Z = -1.2,
    Rot = 0
  }
end
if GetGameProgress() >= 801 and CheckGameFlag(1924) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 56,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0032b0.lbn",
    X = -0.52,
    Y = 0.0078,
    Z = 0.3,
    Rot = 0
  }
end
if GetGameProgress() >= 901 and CheckGameFlag(541) == true and CheckGameFlag(1235) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065a.lbn",
    X = -1.0852,
    Y = 0.0078,
    Z = 0.3787,
    Rot = 0
  }
end
if CheckGameFlag(1239) == true and CheckGameFlag(1240) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065f.lbn",
    X = -1.0852,
    Y = 0.0078,
    Z = 0.3787,
    Rot = 0
  }
end
if CheckGameFlag(1880) == true and CheckGameFlag(1881) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 93,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub03/sub_0089d.lbn",
    X = 0.17,
    Y = 0.0078,
    Z = 1.25
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
