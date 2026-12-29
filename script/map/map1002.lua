local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 6.4
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = -6.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.3,
  Y0 = -2,
  Z0 = -20,
  X1 = 6.1,
  Y1 = 2,
  Z1 = -6.5,
  Action = 0,
  MapType = 10,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2,
  Z0 = -6.3,
  X1 = 20,
  Y1 = 2,
  Z1 = -6.1,
  Action = 0,
  MapType = 10,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 16.5,
  Y = 0.0078,
  Z = -17.25,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 12,
  PosNo = 3
}
if CheckGameFlag(966) == true and CheckGameFlag(969) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 7 or GetJob(0) == 14) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 13.9548,
    Y = 0.5078,
    Z = -15.0393,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub02/sub_0050g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 966,
    DisableFlag = 969
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 13,
  Y = 0.2,
  Z = -9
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
  X = -8.5376,
  Y = 0.0078,
  Z = 10.5703
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(144) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1002.lbn",
    X = 12.4519,
    Y = 0.0078,
    Z = -12.5212
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 10.1011,
    Y = 0.0078,
    Z = -14.1311
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 14.8948,
    Y = 0.0078,
    Z = -14.1311
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 9.0276,
    Y = 0.0078,
    Z = -9.6755
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 12.9753,
    Y = 0.0078,
    Z = -9.6755
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 11}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 56}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 38}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  MapInfo.PopNum = 0
  MapInfo.PopTime = 0
else
  MapInfo.PopNum = 4
  MapInfo.PopTime = 1
end
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  RegistFieldStartScript("/script/event/evt_0406.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  SetFieldBgmNo(6)
else
  SetFieldBgmNo(5)
end
