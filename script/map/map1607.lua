local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = 5
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = 14
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2.5,
  Z0 = 6,
  X1 = -5.3,
  Y1 = 2.5,
  Z1 = 13,
  Action = 0,
  MapType = 16,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2.5,
  Z0 = 5,
  X1 = 5.3,
  Y1 = 2.5,
  Z1 = 15,
  Action = 0,
  MapType = 16,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 1.3125,
  Y = 0.0078,
  Z = 12.366,
  Radius = 0.2,
  Action = 1,
  MapType = 17,
  MapNo = 1,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1.25,
  Y = 0.0078,
  Z = 11.56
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
  X = -1.0696,
  Y = 0.0078,
  Z = -9.8785
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  RegistFieldStartScript("/script/event/evt_0604.lbn")
end
if CheckGameFlag(580) == true then
  OnGameFlag(583)
end
local1 = 0
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -0.509,
    Y = 0.5078,
    Z = 8.0266
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.228,
    Y = 0.0078,
    Z = 9.9658
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -3.9866,
    Y = 0.0078,
    Z = 10.8772
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 45}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
else
  MapInfo.PopNum = 3
  MapInfo.PopTime = 10
end
SetFieldBgmNo(6)
