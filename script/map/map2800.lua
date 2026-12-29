local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -19
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = -9.9
MapInfo.Camera.Z1 = -10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9.8,
  Y0 = -2,
  Z0 = -20,
  X1 = -9.6,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 28,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -15.02,
  Y = 0.14,
  Z = -16.75,
  Radius = 0.2,
  Action = 1,
  MapType = 10,
  MapNo = 0,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -15.03,
  Y = 0.2,
  Z = -16.1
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
if GetGameProgress() == 411 and CheckGameFlag(14) == false then
  RegistFieldStartScript("/script/event/evt_0431.lbn")
elseif GetGameProgress() == 501 and CheckGameFlag(11) == false then
  RegistFieldStartScript("/script/event/evt_0509.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 0
if GetGameProgress() == 408 and CheckGameFlag(14) == false then
  MapInfo.PopPosNum = local1
elseif GetGameProgress() == 411 and CheckGameFlag(14) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -14.9612,
    Y = 0.0078,
    Z = -14.3445
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -12.7993,
    Y = 0.0078,
    Z = -13.3105
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 408 and CheckGameFlag(14) == false then
  MapInfo.PopEnmNum = local1
elseif GetGameProgress() == 411 and CheckGameFlag(14) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 12}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 13}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 408 and CheckGameFlag(14) == false then
elseif GetGameProgress() == 411 and CheckGameFlag(14) == false then
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 6
end
SetFieldBgmNo(4)
