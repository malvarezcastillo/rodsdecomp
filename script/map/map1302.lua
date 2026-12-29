local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.15
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = 6.15
MapInfo.Camera.Z1 = -5.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = -12,
  X1 = -0.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 13,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.2,
  Y0 = -2,
  Z0 = -12,
  X1 = 6.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 13,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -5.8,
  X1 = 6,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 13,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 2.1162,
  Y = 0.0078,
  Z = -10.8,
  Radius = 0.2,
  Action = 1,
  MapType = 35,
  MapNo = 7,
  PosNo = 3
}
MapInfo.AreaNum = local1
if GetGameProgress() == 105 then
  RegistFieldStartScript("/script/event/evt_0106.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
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
  X = 10.75,
  Y = 0.0078,
  Z = 8.45
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 1.9424,
  Y = 0.0078,
  Z = -8.4985
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.4514,
  Y = 0.0078,
  Z = -7.5991
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.2148,
  Y = 0.0078,
  Z = -10.2227
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 3
SetFieldBgmNo(5)
