local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.1
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = -4.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.2,
  Y0 = -2,
  Z0 = -7,
  X1 = -6.4,
  Y1 = 2,
  Z1 = -8,
  Action = 0,
  MapType = 35,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2.5,
  Z0 = -4.1,
  X1 = -0.5,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 35,
  MapNo = 2,
  PosNo = -1
}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.1997,
    Y = 0.0078,
    Z = -10.1985,
    Radius = 0.2,
    Action = 1,
    MapType = 80,
    MapNo = 0,
    PosNo = 4
  }
end
if GetGameProgress() == 415 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.1997,
    Y = 0.0078,
    Z = -10.1985,
    Radius = 2,
    Action = 2,
    Script = "/script/event/evt_0456.lbn",
    GameProgL = 415,
    GameProgH = 415,
    EnableFlag = -1,
    DisableFlag = -1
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8,
  Y = 0.0078,
  Z = -5.8999999999999995
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.8828,
  Y = 0.0078,
  Z = -10.1985
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.3391,
  Y = 0.0078,
  Z = -8.6946
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.9194,
  Y = 0.0078,
  Z = -7.7427
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.1663,
  Y = 0.0078,
  Z = -6.7488
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 12}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 13}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 14}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 4
SetFieldBgmNo(4)
