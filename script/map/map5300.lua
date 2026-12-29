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
  X = 0.68,
  Y = 0,
  Z = 1.75,
  Radius = 0.2,
  Action = 1,
  MapType = 94,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.2,
  Y = 0.0078,
  Z = 1.3
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_lig_wShop.lbn",
  X = -0.7256,
  Y = 0.0078,
  Z = 0.5690999999999999,
  Rot = 1
}
if CheckGameFlag(1927) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 27,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0032d0.lbn",
    X = 0.81,
    Y = 0.0078,
    Z = -0.66,
    Rot = 1
  }
end
if GetGameProgress() >= 900 and CheckGameFlag(1880) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 93,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub03/sub_0089a.lbn",
    X = 0.957,
    Y = 0.0078,
    Z = -0.159
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
