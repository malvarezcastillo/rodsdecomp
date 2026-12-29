local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.1
MapInfo.Camera.Z0 = -11
MapInfo.Camera.X1 = 10
MapInfo.Camera.Z1 = 2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -7,
  X1 = -3.4,
  Y1 = 2,
  Z1 = -2,
  Action = 0,
  MapType = 29,
  MapNo = 4,
  PosNo = -1
}
if GetGameProgress() == 411 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 6.5,
    Y = 0.0078,
    Z = -5.5,
    Radius = 4,
    Action = 2,
    Script = "/script/event/evt_0417.lbn",
    GameProgL = 411,
    GameProgH = 411,
    EnableFlag = -1,
    DisableFlag = 16
  }
end
if GetGameProgress ~= 411 and CheckGameFlag(603) == true and CheckGameFlag(606) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 5 or GetJobLevel(0) >= 0 and GetJob(0) == 12) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 6.6466,
    Y = 0.0078,
    Z = -4.9021,
    Radius = 1,
    Action = 2,
    Script = "/script/sub00/sub_0022g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 603,
    DisableFlag = 606
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
if CheckGameFlag(1839) == true and CheckGameFlag(1835) == false then
  RegistFieldStartScript("/script/sub04/sub_0091j.lbn")
end
local1 = 0
if CheckGameFlag(154) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2905.lbn",
    X = 7.5039,
    Y = 0.0078,
    Z = -8.238
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 411 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.9146,
    Y = 0.0078,
    Z = -3.7261
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.178,
    Y = 0.0078,
    Z = -6.1387
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 6.1858,
    Y = 0.0078,
    Z = -7.7366
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 6.1858,
    Y = 0.0078,
    Z = -2.4729
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 411 then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 12}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 21}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
  MapInfo.PopEnmNum = local1
end
local1 = 0
if GetGameProgress() == 411 then
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
if GetGameProgress() == 1000 then
else
  SetFieldBgmNo(4)
end
