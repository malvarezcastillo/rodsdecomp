local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.8
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = 6.15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 6.2,
  X1 = 12,
  Y1 = 2,
  Z1 = 6.4,
  Action = 0,
  MapType = 13,
  MapNo = 15,
  PosNo = -1
}
if CheckGameFlag(610) == true and CheckGameFlag(613) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 3 or GetJob(0) == 10) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 9.4775,
    Y = 0.0078,
    Z = 3.5937,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub00/sub_0023g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 610,
    DisableFlag = 613
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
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
if CheckGameFlag(104) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1311.lbn",
    X = 6.9275,
    Y = 0.0078,
    Z = 1.4617
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.3679,
  Y = 0.0078,
  Z = 2.0591
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.6482,
  Y = 0.0078,
  Z = 3.2007
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.9365,
  Y = 0.0078,
  Z = 4.3306
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 3}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 2
if CheckGameFlag(1527) == true then
  OnGameFlag(1546)
end
if CheckGameFlag(1527) == true and CheckGameFlag(1546) == true and CheckGameFlag(1550) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
  RegistFieldStartScript("/script/sub03/sub_0074g.lbn")
end
if CheckGameFlag(1643) == true and CheckGameFlag(1646) == false and SearchPartyMember(2) == true and SearchPartyMember(1) == true then
  RegistFieldStartScript("/script/sub04/sub_0096g.lbn")
end
SetFieldBgmNo(5)
