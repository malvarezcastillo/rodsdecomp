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
  MapType = 93,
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
  MapType = 84,
  MapNo = 1,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.35,
  Y = 0.0078,
  Z = 0.45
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
  ID = 3,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_09.lbn",
  X = 0.709,
  Y = 0.0078,
  Z = -0.5129,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 1,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_jun_hotel.lbn",
  X = -0.05,
  Y = 0.0078,
  Z = -0.14379999999999998,
  Rot = 1
}
if CheckGameFlag(1811) == true and CheckGameFlag(1815) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 12,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0086g.lbn",
    X = 1.321289,
    Y = 0.00781,
    Z = 0.14917,
    Rot = 0
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
