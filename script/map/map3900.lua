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
  MapType = 91,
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
  MapType = 39,
  MapNo = 1,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.27,
  Y = 0.0078,
  Z = 0.65
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0359,
  Y = 0.0078,
  Z = 1.0341
}
MapInfo.PosNum = local1
local1 = 0
if GetGameProgress() >= 901 and CheckGameFlag(654) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 12,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0066a.lbn",
    X = 0.8600000000000001,
    Y = 0.0078,
    Z = -0.32,
    Rot = 0
  }
end
if CheckGameFlag(1412) == true and CheckGameFlag(1413) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 92,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub02/sub_0066f.lbn",
    X = 1.06,
    Y = 0.0078,
    Z = -0.12,
    Rot = 0
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 1,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_mor_hotel.lbn",
  X = -0.05,
  Y = 0.0078,
  Z = -0.14379999999999998,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() >= 406 and GetGameProgress() < 411 then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(2)
end
