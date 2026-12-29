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
  X = 0.7,
  Y = 0,
  Z = 1.05,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 13.59,
  Y = 0.0078,
  Z = -2.7
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 28,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_pro_smy.lbn",
  X = 0.854,
  Y = 0.0078,
  Z = -0.0801
}
if CheckGameFlag(686) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 87,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0023a.lbn",
    X = -0.5571,
    Y = 0.00781,
    Z = 0.1552,
    Rot = 1
  }
end
if CheckGameFlag(1650) == true and CheckGameFlag(1652) == false and GetGameProgress() >= 1400 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 62,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0097a.lbn",
    X = -0.2,
    Y = 0.0078,
    Z = -0.64
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
