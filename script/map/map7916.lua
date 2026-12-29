local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -2
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = 2
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.2,
  Y = 0.0078,
  Z = -4.2,
  Radius = 0.2,
  Action = 1,
  MapType = 17,
  MapNo = 8,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2,
  Y0 = -2,
  Z0 = 5.2,
  X1 = 2,
  Y1 = 2,
  Z1 = 5.4,
  Action = 0,
  MapType = 79,
  MapNo = 0,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 1,
  Z = 1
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
  X = 7.5164,
  Y = 0.0078,
  Z = 9.5006
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -3
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
