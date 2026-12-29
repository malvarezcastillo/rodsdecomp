local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.2
MapInfo.Camera.Z0 = -3.2
MapInfo.Camera.X1 = 3.2
MapInfo.Camera.Z1 = 3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 3.1,
  X1 = 15,
  Y1 = 2,
  Z1 = 3.2,
  Action = 0,
  MapType = 17,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(166) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1704.lbn",
    X = 0.3069,
    Y = 0.0078,
    Z = -1.1533
  }
end
MapInfo.FixNpcInfoNum = local1
if SearchPartyMember(1) == true and SearchPartyMember(3) == true and CheckGameFlag(1340) == true and CheckGameFlag(1341) == false then
  RegistFieldStartScript("/script/sub04/sub_0098e.lbn")
end
if CheckGameFlag(1706) == true and CheckGameFlag(1709) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  RegistFieldStartScript("/script/sub03/sub_0081g.lbn")
end
SetFieldBgmNo(6)
