local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8.5,
  Y = 0.0078,
  Z = 12,
  Radius = 0.2,
  Action = 1,
  MapType = 15,
  MapNo = 3,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2.5,
  Z0 = 3.8,
  X1 = -9,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 25,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2.5,
  Z0 = 6.5,
  X1 = -3.8,
  Y1 = 2,
  Z1 = 8.5,
  Action = 0,
  MapType = 25,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.5,
  Y = 0.0078,
  Z = 11.04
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if CheckGameFlag(1970) == true and CheckGameFlag(1971) == false then
  RegistFieldStartScript("/script/sub02/sub_0060f.lbn")
end
if CheckGameFlag(551) == true and CheckGameFlag(552) == false then
  RegistFieldStartScript("/script/sub01/sub_0030d.lbn")
end
if CheckGameFlag(844) == true and CheckGameFlag(848) == false then
  RegistFieldStartScript("/script/sub01/sub_0045g.lbn")
end
if CheckGameFlag(1599) == true and CheckGameFlag(1603) == false then
  RegistFieldStartScript("/script/sub03/sub_0079s.lbn")
end
if GetGameProgress() == 302 and CheckGameFlag(8) == false then
  RegistFieldStartScript("/script/event/evt_0305.lbn")
end
SetFieldBgmNo(8)
