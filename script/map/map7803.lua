local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 8.8
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = 15.2
MapInfo.Camera.Z1 = -5.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = 0,
  Z0 = -5.8,
  X1 = 15,
  Y1 = 2,
  Z1 = -5.6,
  Action = 0,
  MapType = 78,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 12.0144,
  Y = 0.0078,
  Z = -11.4749,
  Radius = 0.2,
  Action = 1,
  MapType = 10,
  MapNo = 6,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0.5,
  Z = 9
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
  X = -12.5164,
  Y = 0.0078,
  Z = 16.5245
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
