local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = -5.85
MapInfo.Camera.Z1 = 0.09999999999999998
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -6.2,
  X1 = -6,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 13,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.8,
  Y0 = -2,
  Z0 = -6,
  X1 = -5.6,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 13,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = 0.2,
  X1 = -6,
  Y1 = 2,
  Z1 = 0.4,
  Action = 0,
  MapType = 13,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -11,
  Y = 0.0078,
  Z = -2.4,
  Radius = 0.2,
  Action = 1,
  MapType = 12,
  MapNo = 3,
  PosNo = 3
}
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
  X = 9.7,
  Y = 0.0078,
  Z = 9.2
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -7.8252,
  Y = 0.0078,
  Z = -4.7795
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.2612,
  Y = 0.0078,
  Z = -3.1816
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.6152,
  Y = 0.0078,
  Z = -2.5798
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 0}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 30
if CheckGameFlag(1527) == true and CheckGameFlag(1544) == true and CheckGameFlag(1548) == false then
  OffGameFlag(1544)
end
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
