local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.05
MapInfo.Camera.Z0 = -11.2
MapInfo.Camera.X1 = 3.05
MapInfo.Camera.Z1 = -3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.1,
  Y0 = -2,
  Z0 = -15,
  X1 = -3.2,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.1,
  Y0 = -2,
  Z0 = -15,
  X1 = 3.2,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.0696,
  Y = 0.0078,
  Z = -10.4785,
  Radius = 0.2,
  Action = 1,
  MapType = 16,
  MapNo = 7,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1.3125,
  Y = 0.0078,
  Z = 11.766
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 0.3701,
  Y = 0.5078,
  Z = -6.5146
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
