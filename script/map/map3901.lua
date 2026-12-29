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
  X = 0.25,
  Y = 0,
  Z = 1.3,
  Radius = 0.2,
  Action = 1,
  MapType = 39,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.415,
  Y = 0.0078,
  Z = 0.7993
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 6,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/morrocc-town_09.lbn",
  X = 0.0393,
  Y = 0.0078,
  Z = 0.3298,
  Rot = 1
}
if CheckGameFlag(1509) == true and CheckGameFlag(1513) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 32,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub03/sub_0072h.lbn",
    X = -0.657715,
    Y = 0.007812,
    Z = 1.084229,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
