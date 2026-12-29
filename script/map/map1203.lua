local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.1
MapInfo.Camera.Z0 = -0.3
MapInfo.Camera.X1 = 13
MapInfo.Camera.Z1 = 13
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = 0,
  X1 = -0.4,
  Y1 = 2,
  Z1 = 13,
  Action = 0,
  MapType = 12,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -0.2,
  X1 = 13,
  Y1 = 2,
  Z1 = -0.4,
  Action = 0,
  MapType = 12,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 10.2,
  Y = 0.0078,
  Z = 9.2,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 4,
  PosNo = 3
}
if CheckGameFlag(71) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -0.2,
    Y0 = -2,
    Z0 = 0,
    X1 = 0,
    Y1 = 2,
    Z1 = 13,
    Action = 2,
    Script = "/script/event/evt_0222.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = 35,
    DisableFlag = 74
  }
end
if CheckGameFlag(1781) == true and CheckGameFlag(1785) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 2.923828,
    Y = 0.007812,
    Z = 1.603516,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0085g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1781,
    DisableFlag = 1785
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 4,
  Y = 1,
  Z = 4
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
  X = -10.5,
  Y = 0.0078,
  Z = -2.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(112) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1203.lbn",
    X = 9.8899,
    Y = 0.0078,
    Z = 3.1499
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if CheckGameFlag(620) == true and CheckGameFlag(622) == false then
elseif GetGameProgress() < 200 then
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.4443,
    Y = 0.0078,
    Z = 2.9006
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 7.5896,
    Y = 0.0078,
    Z = 3.6646
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 9.406,
    Y = 0.0078,
    Z = 8.4209
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 1.7217,
    Y = 0.0078,
    Z = 6.271
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 5.3201,
    Y = 0.0078,
    Z = 8.3645
  }
end
MapInfo.PopPosNum = local1
local1 = 0
if CheckGameFlag(620) == true and CheckGameFlag(622) == false then
elseif GetGameProgress() < 200 then
else
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 26}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 27}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 1}
end
MapInfo.PopEnmNum = local1
if CheckGameFlag(620) == true and CheckGameFlag(622) == false then
elseif GetGameProgress() < 200 then
else
  MapInfo.PopNum = 5
  MapInfo.PopTime = 3
end
if GetGameProgress() == 206 and CheckGameFlag(314) == false then
  OnGameFlag(314)
end
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if GetGameProgress() == 206 and CheckGameFlag(35) == false then
  RegistFieldStartScript("/script/event/evt_0219.lbn")
elseif GetGameProgress() == 300 and CheckGameFlag(1900) == false then
  RegistFieldStartScript("/script/sub00/sub_0005d.lbn")
end
if GetGameProgress() >= 102 and GetGameProgress() <= 104 then
  SetFieldBgmNo(11)
elseif GetGameProgress() == 1200 then
  SetFieldBgmNo(21)
else
  SetFieldBgmNo(5)
end
