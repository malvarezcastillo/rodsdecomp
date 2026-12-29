local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.05
MapInfo.Camera.Z0 = 2.5
MapInfo.Camera.X1 = 4.05
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.1,
  Y0 = -2,
  Z0 = 2.5,
  X1 = -4.3,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 30,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.1,
  Y0 = -2,
  Z0 = 2.5,
  X1 = 4.3,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 30,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = 4.2,
  Radius = 0.2,
  Action = 1,
  MapType = 31,
  MapNo = 7,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = 9.5,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 0,
  PosNo = 4
}
if CheckGameFlag(1856) == true and CheckGameFlag(1852) == true and CheckGameFlag(1855) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.3479,
    Y = 0.0078,
    Z = 5.921387,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0099l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1852,
    DisableFlag = 1855
  }
elseif CheckGameFlag(1852) == true and CheckGameFlag(1855) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.3479,
    Y = 0.0078,
    Z = 5.921387,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0099g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1852,
    DisableFlag = 1855
  }
end
if CheckGameFlag(667) == true and CheckGameFlag(670) == false and GetJobLevel(0) >= 20 and GetJob(0) == 16 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.3479,
    Y = 0.0078,
    Z = 5.921387,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0092g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 667,
    DisableFlag = 670
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 8.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.665,
  Y = 0.0078,
  Z = -14.1226
}
MapInfo.PosNum = local1
if GetGameProgress() == 901 and CheckGameFlag(26) == false then
  RegistFieldStartScript("/script/event/evt_0901.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 0
if GetGameProgress() == 901 and CheckGameFlag(26) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 0.0107,
    Y = 0.0078,
    Z = 5.2275
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.4763,
    Y = 0.0078,
    Z = 5.7009
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -2.23,
    Y = 0.0078,
    Z = 7.0398
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.9363,
    Y = 0.0078,
    Z = 6.0059
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 901 and CheckGameFlag(26) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 16}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 50}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 901 and CheckGameFlag(26) == false then
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
SetFieldBgmNo(7)
