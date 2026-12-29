local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 0.8
MapInfo.Camera.Z0 = -14.2
MapInfo.Camera.X1 = 9.2
MapInfo.Camera.Z1 = -5.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.8,
  Y0 = 0,
  Z0 = -14,
  X1 = 0.6,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 78,
  MapNo = 1,
  PosNo = -1
}
if CheckGameFlag(1744) == true and CheckGameFlag(1741) == true and CheckGameFlag(1748) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 4.1067,
    Y = 0.5078,
    Z = -9.6018,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub03/sub_0083l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1741,
    DisableFlag = 1748
  }
elseif CheckGameFlag(1741) == true and CheckGameFlag(1748) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 4.1067,
    Y = 0.5078,
    Z = -9.6018,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub03/sub_0083g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1741,
    DisableFlag = 1748
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0.5,
  Z = 9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(147) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7802.lbn",
    X = 7.9453,
    Y = 0.5078,
    Z = -6.6938
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(1004) == true and CheckGameFlag(1008) == false and SearchPartyMember(3) == true then
  RegistFieldStartScript("/script/sub02/sub_0054h.lbn")
end
if CheckGameFlag(637) == true and CheckGameFlag(638) == false then
  RegistFieldStartScript("/script/sub04/sub_0108i.lbn")
end
if CheckGameFlag(1181) == true and CheckGameFlag(1182) == false then
  RegistFieldStartScript("/script/sub02/sub_0061c.lbn")
end
SetFieldBgmNo(5)
