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
  MapType = 91,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 8.61,
  Y = 0.0078,
  Z = 9.8
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 27,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_mor_wShop.lbn",
  X = -0.7256,
  Y = 0.0078,
  Z = 0.5690999999999999,
  Rot = 1
}
if CheckGameFlag(685) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 32,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0022a.lbn",
    X = 0.5568,
    Y = 0.00781,
    Z = -0.551,
    Rot = 0
  }
end
if CheckGameFlag(1180) == false and (CheckGameFlag(1003) == true or CheckGameFlag(1007) == true and SearchPartyMember(3) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 5,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0054a.lbn",
    X = 0,
    Y = 0.0078,
    Z = 0.1,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
if GetQuestID() == -1 and CheckGameFlag(1180) == true and CheckGameFlag(1181) == false then
  RegistFieldStartScript("/script/sub02/sub_0061b.lbn")
end
SetFieldBgmNo(2)
