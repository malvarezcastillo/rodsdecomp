local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 6.4
MapInfo.Camera.Z0 = 6.2
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.3,
  Y0 = -2,
  Z0 = 6.5,
  X1 = 6.1,
  Y1 = 2,
  Z1 = 20,
  Action = 0,
  MapType = 10,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2,
  Z0 = 6.3,
  X1 = 20,
  Y1 = 2,
  Z1 = 6.1,
  Action = 0,
  MapType = 10,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 14,
  Y = 0.0078,
  Z = 17,
  Radius = 0.2,
  Action = 1,
  MapType = 87,
  MapNo = 0,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 13.5,
  Y = 0.2,
  Z = 18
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
  X = 0,
  Y = 0.0078,
  Z = -3.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 10.8625,
  Y = 0.0078,
  Z = 8.0754
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.2463,
  Y = 0.0078,
  Z = 9.4854
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11.9905,
  Y = 0.0078,
  Z = 14.467
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 5}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
