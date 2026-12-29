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
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.67,
  Y = 0,
  Z = 1.02,
  Radius = 0.2,
  Action = 1,
  MapType = 91,
  MapNo = 4,
  PosNo = 0
}
if GetGameProgress() >= 800 and CheckGameFlag(695) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -1.086426,
    Y = 0.007812,
    Z = 0.807861,
    Radius = 0.2,
    Action = 1,
    MapType = 83,
    MapNo = 1,
    PosNo = 1
  }
end
MapInfo.AreaNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -2.21,
  Y = 0.0078,
  Z = -4.01
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.416748,
  Y = 0.0078,
  Z = -0.777588
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_mor_iShop.lbn",
  X = -0.1033,
  Y = 0.0078,
  Z = -0.8826
}
if CheckGameFlag(635) == true or CheckGameFlag(640) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 84,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0108h.lbn",
    X = 0.45,
    Y = 0.0078,
    Z = -0.15,
    Rot = 0
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
