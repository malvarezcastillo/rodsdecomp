local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -6
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = 4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.0371,
  Y = 0.0078,
  Z = 2.9829,
  Radius = 0.2,
  Action = 1,
  MapType = 77,
  MapNo = 0,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -12.4839,
  Y = 0.0078,
  Z = -13.3282
}
MapInfo.PosNum = local1
if CheckGameFlag(1599) == true and CheckGameFlag(1600) == false then
  RegistFieldStartScript("/script/sub03/sub_0079b.lbn")
end
SetFieldBgmNo(8)
