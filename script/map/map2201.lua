local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 7.05
MapInfo.Camera.Z0 = -7
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.1,
  Y0 = -2,
  Z0 = 0,
  X1 = 7.3,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 4,
  PosNo = -1
}
if GetGameProgress() == 606 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0.93,
    Y = 0.5078,
    Z = -5.4,
    Radius = 4,
    Action = 2,
    Script = "/script/event/evt_0611.lbn",
    GameProgL = 606,
    GameProgH = 606,
    EnableFlag = -1,
    DisableFlag = 22
  }
end
if CheckGameFlag(1607) == true and CheckGameFlag(1610) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 4 or GetJob(0) == 11) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 3.0349,
    Y = 0.5078,
    Z = -4.273,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0080g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1607,
    DisableFlag = 1610
  }
end
if CheckGameFlag(1729) == true and CheckGameFlag(1721) == true and CheckGameFlag(1724) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 3.033691,
    Y = 0.007812,
    Z = -4.586426,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0082l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1721,
    DisableFlag = 1724
  }
elseif CheckGameFlag(1721) == true and CheckGameFlag(1724) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 2.4349,
    Y = 0.007812,
    Z = -4.273,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0082g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1721,
    DisableFlag = 1724
  }
end
if CheckGameFlag(1752) == true and CheckGameFlag(1755) == true and CheckGameFlag(1756) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 3.0349,
    Y = 0.5078,
    Z = -4.273,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0084l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1752,
    DisableFlag = 1756
  }
elseif CheckGameFlag(1752) == true and CheckGameFlag(1756) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 3.0349,
    Y = 0.5078,
    Z = -4.273,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0084g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1752,
    DisableFlag = 1756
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(163) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2201.lbn",
    X = -2.7551,
    Y = 0.0078,
    Z = 1.6713
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(8)
