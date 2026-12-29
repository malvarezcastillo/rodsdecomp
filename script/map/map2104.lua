local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.05
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = 5.05
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = -2,
  Z0 = -5.1,
  X1 = 5,
  Y1 = 2,
  Z1 = -5.3,
  Action = 0,
  MapType = 21,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2,
  Z0 = -5,
  X1 = -5.3,
  Y1 = 2,
  Z1 = 5,
  Action = 0,
  MapType = 21,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2,
  Z0 = -5,
  X1 = 5.3,
  Y1 = 2,
  Z1 = 5,
  Action = 0,
  MapType = 21,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = -2,
  Z0 = 5.1,
  X1 = 5,
  Y1 = 2,
  Z1 = 5.3,
  Action = 0,
  MapType = 21,
  MapNo = 7,
  PosNo = -1
}
if GetGameProgress() == 401 and CheckGameFlag(327) == false then
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0,
    Y = 0.0078,
    Z = 0.9,
    Radius = 0.2,
    Action = 1,
    MapType = 20,
    MapNo = 4,
    PosNo = 0
  }
end
if CheckGameFlag(75) == true and CheckGameFlag(76) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -5,
    Y0 = -2,
    Z0 = 4.5,
    X1 = 5,
    Y1 = 2,
    Z1 = 4.7,
    Action = 2,
    Script = "/script/event/evt_0433.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -5,
    Y0 = -2,
    Z0 = -4.5,
    X1 = 5,
    Y1 = 2,
    Z1 = -4.7,
    Action = 2,
    Script = "/script/event/evt_0433.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 4.5,
    Y0 = -2,
    Z0 = 5,
    X1 = 4.7,
    Y1 = 2,
    Z1 = -5,
    Action = 2,
    Script = "/script/event/evt_0433.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8,
  Y = 0.0205,
  Z = -7.800000000000001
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
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if GetGameProgress() == 401 and CheckGameFlag(327) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -2,
    Y = 0.0078,
    Z = -2
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2,
    Y = 0.0078,
    Z = -2
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -2,
    Y = 0.0078,
    Z = 2
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2,
    Y = 0.0078,
    Z = 2
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 401 and CheckGameFlag(327) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 51}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 21}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 401 and CheckGameFlag(327) == false then
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
if CheckGameFlag(1334) == true and CheckGameFlag(1335) == false and SearchPartyMember(2) == true then
  RegistFieldStartScript("/script/sub02/sub_0064e.lbn")
end
if CheckGameFlag(1519) == true and CheckGameFlag(1522) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  RegistFieldStartScript("/script/sub03/sub_0073g.lbn")
end
if GetGameProgress() == 401 and CheckGameFlag(75) == false and CheckGameFlag(76) == false then
  RegistFieldStartScript("/script/event/evt_0423.lbn")
elseif GetGameProgress() == 401 and CheckGameFlag(327) == false and CheckGameFlag(78) == true then
  RegistFieldStartScript("/script/event/evt_0402.lbn")
end
SetFieldBgmNo(4)
