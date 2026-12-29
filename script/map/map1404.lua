local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -4.2
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = 4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2,
  Y0 = -2,
  Z0 = 4.1,
  X1 = 3.5,
  Y1 = 2,
  Z1 = 4.3,
  Action = 0,
  MapType = 14,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2,
  Y0 = -2,
  Z0 = -4.1,
  X1 = -4,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -4.1,
  X1 = 2,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -3.4934,
  Y = 1.5261,
  Z = 0.2,
  Radius = 0.3,
  Action = 1,
  MapType = 15,
  MapNo = 4,
  PosNo = 3
}
if CheckGameFlag(459) == true and CheckGameFlag(462) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 7 or GetJob(0) == 14) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5076,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub00/sub_0025g.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 459,
    DisableFlag = 462
  }
end
if CheckGameFlag(1579) == true and CheckGameFlag(1581) == true and CheckGameFlag(1584) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5076,
    Z = -1.0856,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub03/sub_0076l.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 1581,
    DisableFlag = 1584
  }
elseif CheckGameFlag(1581) == true and CheckGameFlag(1584) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5076,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub03/sub_0076g.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 1581,
    DisableFlag = 1584
  }
end
if CheckGameFlag(856) == true and CheckGameFlag(854) == false and SearchPartyMember(1) == true and SearchPartyMember(2) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5081,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub01/sub_0046h.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 856,
    DisableFlag = 854
  }
end
if CheckGameFlag(524) == true and CheckGameFlag(526) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5081,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub00/sub_0017d.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 524,
    DisableFlag = 526
  }
end
if CheckGameFlag(1838) == true and CheckGameFlag(1839) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5081,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0091i.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 1838,
    DisableFlag = 1839
  }
end
if CheckGameFlag(1303) == true and CheckGameFlag(1304) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.5696,
    Y = 1.5081,
    Z = -1.3066,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0102e.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 1303,
    DisableFlag = 1304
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
  X = 3.2114,
  Y = 1.5244,
  Z = 0.2
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(117) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1404.lbn",
    X = -0.4805,
    Y = 1.512,
    Z = -0.6956
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 0.2322,
  Y = 1.0076,
  Z = 2.4861
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 5
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
