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
  X = 1.2,
  Y = 0,
  Z = 1.33,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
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
  MapType = 36,
  MapNo = 1,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.3,
  Y = 0.0078,
  Z = 0.59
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
  ScriptName = "/script/event/town_gef_hotel.lbn",
  X = -0.0623,
  Y = 0.0078,
  Z = -0.1887,
  Rot = 1
}
if CheckGameFlag(1970) == true and CheckGameFlag(1971) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 10,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0060h.lbn",
    X = 0.75,
    Y = 0.0078,
    Z = -0.5
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 304 and CheckGameFlag(83) == true then
  SetFieldBgmNo(21)
elseif GetGameProgress() == 400 and CheckGameFlag(344) == false then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(2)
end
