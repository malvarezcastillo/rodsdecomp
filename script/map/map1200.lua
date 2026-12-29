local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -13
MapInfo.Camera.Z0 = -13
MapInfo.Camera.X1 = 0.1
MapInfo.Camera.Z1 = 0.05
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = -13,
  X1 = 0.4,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 12,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -13,
  Y0 = -2,
  Z0 = 0.2,
  X1 = 0,
  Y1 = 2,
  Z1 = 0.4,
  Action = 0,
  MapType = 12,
  MapNo = 2,
  PosNo = -1
}
if CheckGameFlag(73) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 0,
    Y0 = -2,
    Z0 = -13,
    X1 = 0.2,
    Y1 = 2,
    Z1 = 0,
    Action = 2,
    Script = "/script/event/evt_0226.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = 72,
    DisableFlag = -1
  }
end
if CheckGameFlag(74) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -13,
    Y0 = -2,
    Z0 = 0,
    X1 = 0,
    Y1 = 2,
    Z1 = 0.2,
    Action = 2,
    Script = "/script/event/evt_0229.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = 74,
    DisableFlag = -1
  }
end
if GetGameProgress() == 206 and CheckGameFlag(74) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -9.4158,
    Y = 0.5078,
    Z = -9.6018,
    Radius = 3.3,
    Action = 2,
    Script = "/script/event/evt_0211.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = -1,
    DisableFlag = 5
  }
end
if CheckGameFlag(572) == true and CheckGameFlag(575) == true and CheckGameFlag(576) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -5.591,
    Y = 0.0078,
    Z = -8.704,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub00/sub_0027i.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 572,
    DisableFlag = 576
  }
end
if CheckGameFlag(791) == true and CheckGameFlag(795) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 1 or GetJob(0) == 8) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.755,
    Y = 0.5078,
    Z = -9.32,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub01/sub_0040g.lbn",
    GameProgL = -1,
    GameProgH = 9999,
    EnableFlag = 791,
    DisableFlag = 795
  }
end
if CheckGameFlag(1491) == true and CheckGameFlag(1495) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.755,
    Y = 0.5078,
    Z = -9.32,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub03/sub_0070g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1491,
    DisableFlag = 1495
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -5,
  Y = 1,
  Z = -4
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
if CheckGameFlag(109) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1200.lbn",
    X = -1.7205,
    Y = 0.5078,
    Z = -1.6785
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.2458,
  Y = 0.5078,
  Z = -8.4312
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.708,
  Y = 0.5078,
  Z = -10.0291
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.7053,
  Y = 0.5078,
  Z = -4.9194
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.1853,
  Y = 0.0078,
  Z = -3.4524
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.9839,
  Y = 0.0078,
  Z = -6.3894
}
MapInfo.PopPosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 27}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 4}
MapInfo.PopEnmNum = local1
if GetGameProgress() == 206 and CheckGameFlag(74) == true then
  MapInfo.PopNum = 0
  MapInfo.PopTime = 0
else
  MapInfo.PopNum = 5
  MapInfo.PopTime = 3
end
if GetGameProgress() == 206 and CheckGameFlag(73) == false and CheckGameFlag(72) == true then
  RegistFieldStartScript("/script/event/evt_0225.lbn")
end
if GetGameProgress() == 206 and CheckGameFlag(312) == false then
  OnGameFlag(312)
end
SetFieldBgmNo(5)
