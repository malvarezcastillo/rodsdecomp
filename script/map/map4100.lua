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
  MapType = 91,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.049999999999999,
  Y = 0.0078,
  Z = 12.299999999999999
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 28,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_mor_smy.lbn",
  X = 0.854,
  Y = 0.0078,
  Z = -0.0801
}
if CheckGameFlag(1180) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 7,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0054k.lbn",
    X = -0.65,
    Y = 0.0078,
    Z = -0.03,
    Rot = 1
  }
end
if CheckGameFlag(1181) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 7,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0061f0.lbn",
    X = -0.65,
    Y = 0.0078,
    Z = -0.03,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
