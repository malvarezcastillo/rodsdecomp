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
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.782959,
  Y = 0.007812,
  Z = -0.188721
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10.4,
  Y = 0.0078,
  Z = -11.6
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 0,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/quest/bar_00_gef.lbn",
  X = -1.1079,
  Y = 0.0078,
  Z = -0.35
}
if CheckGameFlag(1971) == true and CheckGameFlag(1972) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 10,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0060a.lbn",
    X = -0.575195,
    Y = 0.0078,
    Z = -1.05957
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 15,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0035a.lbn",
  X = -0.06999999999999998,
  Y = 0.0078,
  Z = -0.63
}
if GetGameProgress() >= 505 and CheckGameFlag(452) == true and CheckGameFlag(784) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 91,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub01/sub_0039a.lbn",
    X = 1.74,
    Y = 0.0078,
    Z = 0
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
