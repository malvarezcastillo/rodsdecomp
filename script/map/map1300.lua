local local1 = 5
local local2 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = -5.8
MapInfo.Camera.Z1 = -5.7
local2 = 0
local2 = local2 + 1
MapInfo.Area[local2] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -4,
  X1 = -6,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 13,
  MapNo = 4,
  PosNo = -1
}
if CheckGameFlag(1864) == true and CheckGameFlag(1860) == true and CheckGameFlag(1863) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = -8.991,
    Y = 0.0078,
    Z = -8.3858,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub04/sub_0100l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1860,
    DisableFlag = 1863
  }
elseif CheckGameFlag(1860) == true and CheckGameFlag(1863) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = -8.991,
    Y = 0.0078,
    Z = -8.3858,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub04/sub_0100g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1860,
    DisableFlag = 1863
  }
end
MapInfo.AreaNum = local2
local2 = 1
MapInfo.Pos[local2] = {
  X = 0,
  Y = 1,
  Z = 0
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 3,
  Y = 1,
  Z = 3
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local2
local2 = 0
if CheckGameFlag(101) == false then
  local2 = local2 + 1
  MapInfo.FixNpcInfo[local2] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1300.lbn",
    X = -6.9561,
    Y = 0.0066,
    Z = -9.4495
  }
end
MapInfo.FixNpcInfoNum = local2
if GetGameProgress() == 300 and CheckGameFlag(1902) == true and CheckGameFlag(1903) == false then
  RegistFieldStartScript("/script/sub00/sub_0005h.lbn")
end
if CheckGameFlag(1945) == true and CheckGameFlag(1946) == false then
  RegistFieldStartScript("/script/sub02/sub_0055d.lbn")
end
if CheckGameFlag(1637) == true and CheckGameFlag(1640) == false and SearchPartyMember(2) == true then
  RegistFieldStartScript("/script/sub02/sub_0062g.lbn")
end
if CheckGameFlag(1527) == true then
  OnGameFlag(1544)
end
if CheckGameFlag(1527) == true and CheckGameFlag(1544) == true and CheckGameFlag(1548) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
  RegistFieldStartScript("/script/sub03/sub_0074g.lbn")
end
if CheckGameFlag(645) == true and CheckGameFlag(649) == false then
  RegistFieldStartScript("/script/sub04/sub_0107g.lbn")
end
if CheckGameFlag(1837) == true and CheckGameFlag(1838) == false then
  RegistFieldStartScript("/script/sub04/sub_0091h.lbn")
end
if CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(local1)
end
