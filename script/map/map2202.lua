local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
if GetGameProgress() >= 802 then
  MapInfo.PopPos = {}
  MapInfo.PopEnmInfo = {}
  MapInfo.PopAreaInfo = {}
end
MapInfo.Camera.X0 = 15.05
MapInfo.Camera.Z0 = -17
MapInfo.Camera.X1 = 7
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 15.1,
  Y0 = -2,
  Z0 = -7,
  X1 = 15.3,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 5,
  PosNo = -1
}
if GetGameProgress() >= 800 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11,
    Y = 0.0078,
    Z = -12,
    Radius = 0.2,
    Action = 1,
    MapType = 94,
    MapNo = 0,
    PosNo = 0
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
  X = 10.3,
  Y = 0.5078,
  Z = -10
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
if GetGameProgress() >= 802 then
  local1 = 1
  MapInfo.PopPos[local1] = {
    X = 12.7839,
    Y = 0.0078,
    Z = -5.9084
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 10.5281,
    Y = 0.0078,
    Z = -5.3445
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 8.6482,
    Y = 0.0078,
    Z = -7.3184
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 11.28,
    Y = 0.0078,
    Z = -9.3862
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 12.9719,
    Y = 0.0078,
    Z = -10.0442
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 15}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 35}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 8
end
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(8)
