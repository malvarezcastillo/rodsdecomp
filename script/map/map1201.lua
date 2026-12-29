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
MapInfo.Camera.Z0 = -13
MapInfo.Camera.X1 = 13
MapInfo.Camera.Z1 = 0.05
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = -13,
  X1 = -0.4,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 12,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 0.2,
  X1 = 13,
  Y1 = 2,
  Z1 = 0.4,
  Action = 0,
  MapType = 12,
  MapNo = 3,
  PosNo = -1
}
if CheckGameFlag(594) == true and CheckGameFlag(599) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 2 or GetJob(0) == 9) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 5.591,
    Y = 0.0078,
    Z = -8.704,
    Radius = 1,
    Action = 2,
    Script = "/script/sub00/sub_0021g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 594,
    DisableFlag = 599
  }
end
if CheckGameFlag(815) == true and CheckGameFlag(818) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 3 or GetJob(0) == 10) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 5.8472,
    Y = 0.0078,
    Z = -1.848,
    Radius = 1,
    Action = 2,
    Script = "/script/sub01/sub_0043g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 815,
    DisableFlag = 818
  }
end
if CheckGameFlag(72) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 0,
    Y0 = -2,
    Z0 = 0,
    X1 = 13,
    Y1 = 2,
    Z1 = 0.2,
    Action = 2,
    Script = "/script/event/evt_0224.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = 71,
    DisableFlag = 74
  }
end
MapInfo.AreaNum = local1
local1 = 0
if CheckGameFlag(110) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1201.lbn",
    X = 1.1,
    Y = 0.5078,
    Z = -4.5
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 9.9224,
  Y = 0.0078,
  Z = -9.948
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 10.2788,
  Y = 0.0078,
  Z = 8.0029
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
if GetGameProgress() >= 206 then
  local1 = 1
  MapInfo.PopPos[local1] = {
    X = 5.3162,
    Y = 0.0078,
    Z = -8.531
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 9.4519,
    Y = 0.0078,
    Z = -8.907
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 5.8801,
    Y = 0.5078,
    Z = -4.3953
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.4246,
    Y = 0.0078,
    Z = -1.7397
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 8.2183,
    Y = 0.0078,
    Z = -2.5857
  }
end
MapInfo.PopPosNum = local1
local1 = 0
if GetGameProgress() >= 206 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 33}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 26}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 27}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 2}
end
MapInfo.PopEnmNum = local1
if GetGameProgress() >= 206 then
  MapInfo.PopNum = 5
  MapInfo.PopTime = 3
end
if GetGameProgress() == 206 and CheckGameFlag(72) == false then
  RegistFieldStartScript("/script/event/evt_0223.lbn")
end
if GetGameProgress() == 206 and CheckGameFlag(313) == false then
  OnGameFlag(313)
end
if GetGameProgress() >= 200 then
  SetFieldBgmNo(5)
else
  SetFieldBgmNo(12)
end
