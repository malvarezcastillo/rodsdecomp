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
  X = 0.68,
  Y = 0,
  Z = 1.75,
  Radius = 0.2,
  Action = 1,
  MapType = 93,
  MapNo = 0,
  PosNo = 0
}
if GetGameProgress() >= 800 and CheckGameFlag(696) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 1.5888,
    Y = -0.01,
    Z = -0.222,
    Radius = 0.2,
    Action = 1,
    MapType = 49,
    MapNo = 1,
    PosNo = 1
  }
end
MapInfo.AreaNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.38,
  Y = 0.0078,
  Z = -0.98
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.332,
  Y = 0.0078,
  Z = 1.038
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_jun_wShop.lbn",
  X = -0.7256,
  Y = 0.0078,
  Z = 0.5690999999999999,
  Rot = 1
}
if CheckGameFlag(1236) == true and CheckGameFlag(1237) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065c.lbn",
    X = 0.78,
    Y = 0.0078,
    Z = -0.78
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
